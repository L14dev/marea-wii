from pathlib import Path
f=Path('bt/3rd-party/lwip/dhcp-server/dhserver.c')
s=f.read_text()
s=s[:s.index('static uint8_t *find_dhcp_option')] + '''static uint8_t *find_dhcp_option(uint8_t *attrs,int size,uint8_t attr){
 int i=0;
 while(i<size){
  if(attrs[i]==255)return NULL;
  if(attrs[i]==0){i++;continue;}
  if(i+1>=size||i+2+attrs[i+1]>size)return NULL;
  if(attrs[i]==attr)return attrs+i;
  i+=2+attrs[i+1];
 }
 return NULL;
}
extern int discover,offers,requests,acks,dherr;
''' +s[s.index('static int fill_options'):]
s=s[:s.index('unsigned int n = p->len;')] + '''unsigned int n=p->tot_len;
 if(n>sizeof(dhcp_data))n=sizeof(dhcp_data);
 memset(&dhcp_data,0,sizeof dhcp_data);
 if(n<243||pbuf_copy_partial(p,&dhcp_data,n,0)!=n||dhcp_data.dp_op!=1||memcmp(dhcp_data.dp_magic,magic_cookie,4)) {pbuf_free(p);return;}
 uint8_t *type=find_dhcp_option(dhcp_data.dp_options,n-240,53);
 if(!type||type[1]!=1){pbuf_free(p);return;}
 int msg=type[2];
 switch(msg)
 ''' +s[s.index('{',s.index('switch (dhcp_data.dp_options[2])')):]
s=s.replace('case DHCP_DISCOVER:', 'case DHCP_DISCOVER: discover++;').replace('case DHCP_REQUEST:', 'case DHCP_REQUEST: requests++;')
a=s.index('if (ptr == NULL) break;',s.index('case DHCP_REQUEST:'))
b=s.index('/* 2. does hw-address',a)
s=s[:a]+'''if(ptr==NULL){ptr=dhcp_data.dp_ciaddr;if(!get_addr32(ptr))break;}
 else {if(ptr[1]!=4)break;ptr+=2;}
 '''+s[b:]
s=s.replace('udp_sendto_if(upcb, pp, IP_ADDR_BROADCAST, port, nif);','dherr=udp_sendto_if(upcb, pp, IP_ADDR_BROADCAST, port, nif);').replace('udp_sendto(upcb, pp, IP_ADDR_BROADCAST, port);','dherr=udp_sendto(upcb, pp, IP_ADDR_BROADCAST, port);')
s=s.replace('pbuf_free(pp);','if(!dherr){if(msg==1)offers++;else acks++;} pbuf_free(pp);')
s=s.replace('get_addr32(config->addr),\n\t\t\t\tget_addr32(config->addr),','get_addr32(config->addr),\n                0,')
s=s.replace('sizeof(dhcp_data), PBUF_POOL','sizeof(dhcp_data), PBUF_RAM')
f.write_text(s)
f=Path('bt/platform/lwip/bnep_lwip.c')
s=f.read_text().replace('netif->mtu = 1600;', 'netif->mtu = 1500;')
s=s.replace('/* We allocate a pbuf chain', '''extern int frames,arp,ip4,tcp80,udp67,ipv6;
    frames++;
    if(size>=14){
     int proto=packet[12]*256+packet[13];
     if(proto==0x806)arp++;
     if(proto==0x86dd)ipv6++;
     if(proto==0x800&&size>=34){
      ip4++;
      int i=14+4*(packet[14]&15);
      if(i>=34&&i+4<=size){
       int port=packet[i+2]*256+packet[i+3];
       if(packet[23]==6&&port==80)tcp80++;
       if(packet[23]==17&&port==67)udp67++;
      }
     }
    }
    /* We allocate a pbuf chain''')
f.write_text(s)
