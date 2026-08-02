#include <stdio.h>
#include "function.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#define MAXVAL 100
#define BUFSIZE 100
#define NUMBER '0'
#define NAME 'n'
#define swap_d(t,x,y) {   t _z;\
    _z=y;\
    y=x;\
    x=_z;}


static int buf[BUFSIZE];
static int bufp=0;
static double val[MAXVAL];
static int sp=0;
void push(double f)
{
    if(sp<MAXVAL)
        val[sp++]=f;
    else
        printf("error :stack full,can't push %g\n",f);
}
double pop(void)
{
    if(sp>0)
        return val[--sp];
    else{
        printf("error :stack empty");
        return 0.0;
    }
}

int getch(void)
{
    return (bufp>0)?buf[--bufp]:getchar();
}
void ungetch(int c)
{
    if(bufp<BUFSIZE)
        buf[bufp++]=c;
    else
        printf("ungetch: too many characters\n");
}
void ungets(char s[])
{
    int len=strlen(s);
    while(len>0)
        ungetch(s[--len]);
}
int getop(char s[])
{
    int i,c;
    while((s[0]=c=getch())==' '||c=='\t')
        ;
    s[1]='\0';
    i=0;
    if(islower(c))
    {
        while(islower(s[++i]=c=getch()))
            ;
        if(c!=EOF)
            ungetch(c);
        if(strlen(s)>1)
            return NAME;
        else
            return c;
    }
    if(c == '-') 
    {
        int next = getch();
        if(isdigit(next) || next == '.') {
            s[++i] = next;
            c = next;
    } else {
            if(next != EOF)
                ungetch(next);
            return '-';
        }
    }
    if(!isdigit(c)&&c!='.')
        return c;
    if(isdigit(c))
        while(isdigit(s[++i]=c=getch()))
            ;
    if(c=='.')
        while(isdigit(s[++i]=c=getch()))
            ;
    s[i]='\0';
    if(c!=EOF)
        ungetch(c);
    return NUMBER;
}

int getop_l(char s[])
{
    static int lastc;
    int c,i;
    if(lastc==0)
        c=getch();
    else{
        c=lastc;
        lastc=0;
    };
    while((s[0]=c)==' '||c=='\t')
        c=getch();
    s[1]='\0';
    if(!isdigit(c)&&c!='.')
        return c;
    i=0;
    if(isdigit(c))
        while(isdigit(s[++i]=c=getch()))
            ;
    if(c=='.')
        while(isdigit(s[++i]=c=getch()))
            ;
    s[i]='\0';
    if(c!=EOF)
        lastc=c;
    return NUMBER;
}

void mathfnc(char s[])
{
    double op2;
    if(strcmp(s,"sin")==0)
        push(sin(pop()));
    else if(strcmp(s,"cos")==0)
        push(cos(pop()));
    else if(strcmp(s,"exp")==0)
        push(exp(pop()));
    else if(strcmp(s,"pow")==0)
    {
        op2=pop();
        push(pow(pop(),op2));
    }else
        printf("error : %s not supported\n",s);
}



int atoi_f(char s[])
{
    int i, n;
    n = 0;
    for (i = 0; s[i] >= '0' && s[i] <= '9'; i++)
        n = 10*n + (s[i]-'0');
    return n;
}
int getline_fu(char s[],int lim)
{
    int c,i;
    i=0;
    while(--lim>0&&(c=getchar())!=EOF&&c!='\n')
        s[i++]=c;
    if(c=='\n')
        s[i++]='\n';
    s[i]='\0';
    return i;
}
int strindex(char s[],char t[])
{
    int i,j,k;
    for(i=0;s[i]!='\0';++i)
    {
        for(j=i,k=0;t[k]!='\0'&&s[j]==t[k];++j,++k)
            ;
        if(k>0&&t[k]=='\0')
            return i;
    }
    return -1;
}

double atof_f(const char s[])
{
    int sign,i;
    double val,power;
    for(i=0;isspace(s[i]);++i)
        ;
    sign=(s[i]=='-')?-1:1;
    if(s[i]=='-'||s[i]=='+')
        ++i;
    for(val=0.0;isdigit(s[i]);++i)
        val=val*10+(s[i]-'0');
    if(s[i]=='.')
        ++i;
    for(power=1.0;isdigit(s[i]);++i)
    {
        val=val*10+(s[i]-'0');
        power*=10;
    }
    return sign*val/power;
}


int strrindex(char s[],char t[])
{
    int i,j,k;
    for(i=strlen(s)-strlen(t);i>=0;--i)
    {
        for(j=i,k=0;t[k]!='\0'&&s[j]==t[k];++j,++k)
            ;
        if(k>0&&t[k]=='\0')
            return i;
    }
    return -1;
}


double atof_plus(char s[])
{
    int i,sign,exp;
    double power,val;
    for(i=0;isspace(s[i]);++i)
        ;
    sign=(s[i]=='-')?-1:1;
    if(s[i]=='-'||s[i]=='+')
        ++i;
    for(val=0.0;isdigit(s[i]);++i)
        val=val*10.0+(s[i]-'0');
    if(s[i]=='.')
        ++i;
    for(power=1.0;isdigit(s[i]);++i)
    {
        val=val*10.0+(s[i]-'0');
        power*=10.0;
    }
    val=val*sign/power;
    if(s[i]=='e'||s[i]=='E'){
        ++i;
        sign=(s[i]=='-')?-1:1;
        if(s[i]=='+'||s[i]=='-')
            ++i;
        for(exp=0;isdigit(s[i]);++i)
            exp=exp*10+(s[i]-'0');
        if(sign==1)
            while(exp-->0)
                val*=10.0;
        else
            while(exp-->0)
                val/=10.0;
    }
    return val;
}

void swap_f(int v[],int i,int j)
{
    int temp;
    temp=v[j];
    v[j]=v[i];
    v[i]=temp;
}
void qsort_f(int v[],int left,int right)
{
    int last,i;
    if(left>=right)
        return;
    last=left;
    swap_f(v,left,(right+left)/2);
    for(i=left+1;i<=right;++i)
        if(v[i]<v[left])
            swap_f(v,++last,i);
    swap_f(v,last, left);
    qsort_f(v, left, last-1);
    qsort_f(v, last+1,right);
}



void itoa_v(int n,char s[])
{
    static int i;
    if(n/10)
        itoa_v(n/10, s);
    else
    {
        i=0;
        if(n<0)
            s[i++]='-';
    }
    s[i++]=abs(n%10)+'0';
    s[i]='\0';
}