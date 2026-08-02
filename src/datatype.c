#include "datatype.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#define  MAXWORDS 1000
enum loop{NO,YES};
enum loop loopok=YES;
void test2_2t(int lim)
{
    int c,i=0;
    char s[MAXWORDS]={0};
    while(loopok==YES)
    {
        if(i>=lim-1)
            loopok=NO;
        else if((c=getchar())=='\n')
            loopok=NO;
        else if(c==EOF)
            loopok=NO;
        else
            s[i++]=c;
    }
}
int htoi_t(char s[])
{
    int i,inhex,hexdigit,n;
    i=0;
    if(s[i]=='0')
    {
        ++i;
        if(s[i]=='x'||s[i]=='X')
            ++i;
    }
    n=0;
    inhex=YES;
    for(;inhex==YES;++i)
    {
        if(s[i]>='a'&&s[i]<='f')
            hexdigit=s[i]-'a'+10;
        else if(s[i]>='0'&&s[i]<='9')
            hexdigit=s[i]-'0';
        else if(s[i]>='A'&&s[i]<='F')
            hexdigit=s[i]-'A'+10;
        else
            inhex=NO;
        if(inhex)
            n=n*16+hexdigit;
    }
    return n;
}

void squeeze(char s1[],char s2[])
{
  int i,j,k;
  for(i=k=0;s1[i]!='\0';++i)
  {
    for(j=0;s2[j]!='\0'&&s2[j]!=s1[i];++j)//s1[i]不在s2中
        ;
    if(s2[j]=='\0')
        s1[k++]=s1[i];
  }
  s1[k]='\0';
}

int any(char s1[],char s2[])
{
    int i,j;
    for(i=0;s1[i]!='\0';++i)
        for(j=0;s2[j]!='\0';++j)
           if(s1[i]==s2[j])
                return i;      
    return -1;
}
unsigned setbits(unsigned x,int p,int n,unsigned y)
{
    unsigned mask=~(~0<<n);
    return (x&~(mask<<(p+1-n)))|((y&mask)<<(p+1-n));
}
unsigned invert(unsigned x,int p,int n)
{
    return x^(~(~0<<n)<<(p+1-n));
}
int wordlength()
{
    unsigned v=(unsigned)~0;
    int i;
    for(i=1;(v=v>>1)>0;++i)
        ;
    return i;
}
unsigned rightrot(unsigned x,int n)
{  
    int w = wordlength();
    n %= w;
    return (x >> n) | (x << (w - n));
}
int countbit(unsigned x)
{
    int b;
    for(b=0;x!=0;x&=x-1)
        ++b;
    return b;
}