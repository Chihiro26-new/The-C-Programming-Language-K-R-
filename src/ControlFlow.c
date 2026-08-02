#include "ControlFlow.h"
#include <string.h>

void escape(char s[],char t[])
{
    int i,j;
    for(i=j=0;t[i]!=0;++i)
    {
        switch (t[i])
        {
            case '\t':s[j++]='\\';s[j++]='t';break; 
            case '\n':s[j++]='\\';s[j++]='n';break;
            default:
                s[j++]=t[i];break;
        }
    }
    s[j]='\0';
}
void unescape(char s[],char t[])
{
    int i,j;
    for(i=j=0;t[i]!='\0';++i)
    {
        if(t[i]!='\\')
            s[j++]=t[i];
        else
            switch (t[++i]) 
            {
                case 'n':s[j++]='\n';break;
                case 't':s[j++]='\t';break;
                default:s[j++]='\\';s[j++]=t[i];break;
            }
    }
    s[j]='\0';
}

void expand(char s1[],char s2[])
{
    int i,j;
    char c;
    i=j=0;
    while((c=s1[i++])!='\0')
    {
        if(s1[i]=='-'&& s1[i+1] != '\0' &&s1[i+1]>=c)
        {
            char end=s1[i+1];
            i+=2;
            while(end>=c)
                s2[j++]=c++;
        }else
            s2[j++]=c;
    }
    s2[j]='\0';
}

void shellsort(int v[],int n)
{  
    int i,j,gap,temp;
    for(gap=n/2;gap>0;gap/=2)
        for(i=gap;i<n;++i)
            for(j=i-gap;j>=0&&v[j]>v[j+gap];j-=gap)
            {
                temp=v[j];
                v[j]=v[j+gap];
                v[j+gap]=temp;
            }
}

void reverse(char s[])
{
    int i,j;
    int temp;
    for(i=0,j=strlen(s)-1;i<j;--j,++i)
    {
        temp=s[i];
        s[i]=s[j];
        s[j]=temp;
    }
}


static int myabs(int x)
{
    return x<0?-x:x;
}

void itoa(int n,char s[])
{
    int i,sign;
    i=0;
    sign=n;
    do {
        s[i++]=myabs(n%10)+'0';
    }while ((n/=10)!=0);
    if(sign<0)
        s[i++]='-';
    s[i]='\0';
    reverse(s);
}
void it0b(int n,char s[],int b)
{
    int i,j,sign;
    sign=n;
    i=0;
    do{
        j=myabs(n%b);
        s[i++]=(j<=9)?j+'0':j+'a'-10;
    }while((n/=b)!=0);
    if(sign<0)
        s[i++]='-';
    s[i]='\0';
    reverse(s);
}

void itoa_plus(int n,char s[],int lenth)
{
    int i,sign;
    sign=n;i=0;
    do
    {
        s[i++]=myabs(n%10)+'0';
    }while((n/=10)!=0);
    if(sign<0)
        s[i++]='-';
    if (lenth <= i) lenth = i;
    while(i<lenth)
        s[i++]=' ';
    s[i]='\0';
    reverse(s);
}

int trim(char s[])
{
    int n;
    for(n=strlen(s)-1;n>=0;--n)
        if(s[n]!=' '&&s[n]!='\n'&&s[n]!='\t')
            break;
    s[n+1]='\0';
    return n;
}