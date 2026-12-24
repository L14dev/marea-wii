// Host-only interoperability check. stdin/stdout share a connected TCP socket.
#include <stdio.h>
#include <unistd.h>
#include <assert.h>
#include <string.h>
#include <mbedtls/ssl.h>
#include <mbedtls/entropy.h>
#include <mbedtls/ctr_drbg.h>
const char *tls_status="test";
static int tx(void *p,const unsigned char *b,size_t n){return write(1,b,n);}
static int rx(void *p,unsigned char *b,size_t n){return read(0,b,n);}
static size_t load(const char *path,unsigned char *b){
    FILE *f=fopen(path,"rb"); assert(f);
    size_t n=fread(b,1,2048,f); fclose(f); return n;
}
#define CHECK(x) do {int r=(x);if(r){fprintf(stderr,"%s: %d (%s)\n",#x,r,tls_status);return 1;}}while(0)
int main(void){
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context rng;
    mbedtls_ssl_config conf;
    mbedtls_ssl_context ssl;
    mbedtls_x509_crt cert;
    mbedtls_pk_context key;
    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&rng);
    mbedtls_ssl_config_init(&conf);
    mbedtls_ssl_init(&ssl);
    mbedtls_x509_crt_init(&cert);
    mbedtls_pk_init(&key);
    CHECK(mbedtls_ctr_drbg_seed(&rng,mbedtls_entropy_func,&entropy,NULL,0));
    CHECK(mbedtls_ssl_config_defaults(&conf,MBEDTLS_SSL_IS_SERVER,MBEDTLS_SSL_TRANSPORT_STREAM,MBEDTLS_SSL_PRESET_DEFAULT));
    mbedtls_ssl_conf_rng(&conf,mbedtls_ctr_drbg_random,&rng);
    unsigned char buf[2048];
    size_t n=load("sd:/marea-private/server.der",buf);
    CHECK(mbedtls_x509_crt_parse(&cert,buf,n));
    n=load("sd:/marea-private/key.der",buf);
    CHECK(mbedtls_pk_parse_key(&key,buf,n,NULL,0,mbedtls_ctr_drbg_random,&rng));
    CHECK(mbedtls_ssl_conf_own_cert(&conf,&cert,&key));
    CHECK(mbedtls_ssl_setup(&ssl,&conf));
    mbedtls_ssl_set_bio(&ssl,NULL,tx,rx,NULL);
    CHECK(mbedtls_ssl_handshake(&ssl));
    assert(mbedtls_ssl_read(&ssl,buf,sizeof buf)>=8 && !memcmp(buf,"GET /ok ",8));
    const char *reply="HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nOK";
    assert(mbedtls_ssl_write(&ssl,(const unsigned char*)reply,strlen(reply))==(int)strlen(reply));
    return 0;
}
