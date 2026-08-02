#include "pointer.h"
#include "function.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum {NO,YES};
static int TABINC=8;
int getint(int *pn)
{
    int c,sign,d;
    while(isspace(c=getch()))
        ;
    if(!isdigit(c)&&c!='.'&&c!='-'&&c!='+')
    {
        ungetch(c);
        return 0;
    }
    sign=(c=='-')?-1:1;
    if(c=='+'||c=='-')
    {
        d=c;
        if(!isdigit(c=getch())){
            if(c!=EOF)
                ungetch(c);
            ungetch(d);
            return d;
        }
    }
    for(*pn=0;isdigit(c);c=getch())
        *pn=10 * *pn+(c-'0');
    *pn *=sign;
    if(c!=EOF)
        ungetch(c);
    return c;
}


int getfloat(float *pn)
{
    int sign,c;
    float power;
    while(isspace(c=getch()))
        ;
    if(!isdigit(c)&&c!='.'&&c!='+'&&c!='-')
    {
        ungetch(c);
        return c;
    }
    sign=(c=='-')?-1:1;
    if(c=='+'||c=='-')
        c=getch();
    for(*pn=0;isdigit(c);c=getch())
        *pn =*pn *10+(c-'0');
    if(c=='.')
        c=getch();
    for(power=1.0;isdigit(c);c=getch())
    {
        *pn =*pn *10+(c-'0');
        power*=10.0;
    }
    *pn=*pn * sign/power;
    if(c!=EOF)
        ungetch(c);
    return c;
}
    
int strlen_p(const char *s)
{
    int n;
    for(n=0;*s;++s)
        ++n;
    return n;
}
#define ALLOCSIZE 3000
static char allocbuf[ALLOCSIZE];
static char *allocp=allocbuf;
char *alloc_p(int n)
{
    if(allocbuf+ALLOCSIZE-allocp>=n)
    {
        allocp+=n;
        return allocp-n;
    }else 
        return 0;
}

void afree_p(char *p)
{
    if(p>=allocbuf&&p<allocbuf+ALLOCSIZE)
        allocp=p;
}

void strcpy_p(char *s,const char *t)
{
    while((*s++=*t++)!='\0');
}
int strcmp_p(const char *s,const char *t)
{
    for(;*s==*t;++s,++t)
        if(*s=='\0')
            return 0;
    return (unsigned)*s-(unsigned)*t;
}

void strcat_p(char *s,const char *t)
{
    while(*s) ++s;
    while((*s++=*t++)!='\0');
}

int strend_p(const char *s,const char *t)
{
    const char *ps = s;
    const char *pt = t;
    while(*ps)  ++ps;
    while(*pt)  ++pt;
    while(ps>s&&pt>t)
        if(*--ps!=*--pt)
            return 0;
    if(pt==t)
        return 1;
    return 0;
}

void strncpy_p(char *s,const char *t,int n)
{
    while(n>0&&*t)
    {
        *s++=*t++;
        --n;
    }
    while(n-->0)
        *s++='\0';
}
void strncat_p(char *s,const char *t,int n)
{
    while(*s) ++s;
    while(n-->0&&*t)
    {
        *s++=*t++;
    }
    *s='\0';
}

int strncmp_p(const char *s,const char *t,int n)
{
    for(; n > 0; --n, ++s, ++t)
    {
        if(*s != *t)
            return (unsigned char)*s - (unsigned char)*t;
        if(*s == '\0')  // 两个字符串同时结束
            return 0;
    }
    return 0;
}

int getline_p(int lim,char *s)
{
    int c;
    char *t=s;
    while(--lim>0&&(c=getchar())!=EOF&&c!='\n')
        *s++=c;
    if(c=='\n')
        *s++=c;
    *s='\0';
    return s-t;
}
int atoi_p(const char *s)
{
    int n,sign;
    while(isspace(*s))
        ++s;
    sign=(*s=='-')?-1:1;
    if(*s=='+'||*s=='-')
        ++s;
    for(n=0;isdigit(*s);++s)
        n=n*10+(*s-'0');
    return n*sign;
}
void reverse_p(char *s)
{
    if(!s)return ;
    for(char *t=s+strlen_p(s)-1;s<t;++s,--t)
    {
        char temp;
        temp=*s;
        *s=*t;
        *t=temp;
    }
}
int myabs(int n)
{
    return (n<0)?-n:n;
}
char* itoa_p(char *s,int n)
{
    int sign;
    char *start = s;
    sign=((n<0))?-1:1;
    do {
        *s++=myabs(n%10)+'0';
    }while ((n/=10)!=0);
    if(sign==-1)
        *s++='-';
    *s='\0';
    reverse_p(start);
    return start;
}

int strindex_p(const char *s,const char *t)
{
    const char *b=s;
    const char *p,*r;
    for(;*b!='\0';++b)
    {
        for(p=b,r=t;*r!='\0'&&*p==*r;++p,++r)
            ;
        if(r>t&&*r=='\0')
            return b-s;   
    }
    return -1;
}

#define MAXLINES 500
#define MAXLINE 1000
static char *lineptr[MAXLINES];
int readlines(char *lineptr[],int maxlines)
{
    int len,nlines;
    char *p,line[MAXLINE];
    nlines=0;
    while((len=getline_p(MAXLINE,line))>0)
        if(nlines>=MAXLINES||alloc_p(len)==NULL)
            return -1;
        else
        {
            line[len-1]='\0';
            strcpy_p(p, line);
            lineptr[nlines++]=p;
        };
    return nlines;
}
void writelines(char *lineptr[],int nlines,int decr)
{
    int i;
    if(decr)
        for(i=nlines-1;i>=0;--i)
            printf("%s\n",lineptr[i]);
    else
        for(i=0;i<nlines;++i);
            printf("%s\n",lineptr[i]);
}

void swap_p(void*v[],int i,int j)
{
    void *temp;
    temp=v[i];
    v[i]=v[j];
    v[j]=temp;
}
void qsort_p(char *v[],int left,int right)
{
    int last,i;
    if(left>=right)
        return;
    swap_p((void**)v,left,(right+left)/2);
    last=left;
    for(i=left+1;i<right;++i)
        if(strcmp_p(v[i],v[left])>0)
            swap_p((void**)v,++last,i);
    swap_p((void**)v,last,left);
    qsort_p(v,left,last-1);
    qsort_p(v,last+1,right);
}
static char daytab[2][13]={
    {0,31,28,31,30,31,30,31,31,30,31,30,31},
    {0,31,29,31,30,31,30,31,31,30,31,30,31},
};

int day_of_year(int year,int month,int day)
{
    int i,leap;
    leap=(year%4==0&&year%100!=0||year%400==0);
    if(month<1||month>12)
        return -1;
    if(day<1||day>daytab[leap][month])
        return -1;
    for(i=1;i<month;++i)
        day+=daytab[leap][i];
    return day;
}

void month_day(int year,int yearday,int *pmonth,int *pday)
{
    int i,leap;
    leap=(year%4==0&&year%100!=0||year%400==0);
    for(i=1;yearday>daytab[leap][i];++i)
        yearday-=daytab[leap][i];
    *pmonth=i;
    *pday=yearday;
}
int day_of_year_pointer(int year,int month,int day)
{
    int leap;
    char *p;
    leap=(year%4==0&&year%100!=0||year%400==0);
    p=daytab[leap];
    if(month<1||month>12)
        return -1;
    if(day<1||day>daytab[leap][month])
        return -1;
    while(--month)
        day+=*++p;
    return day;
}
void month_day_pointer(int year,int yearday,int *pmonth,int *pday)
{
    int leap;
    char *p;
    leap=(year%4==0&&year%100!=0||year%400==0);
    p=daytab[leap];
    while(yearday>*++p)
        yearday-=*p;
    *pmonth=p-*(daytab+leap);
    *pday=yearday;
}
int find_p(int argc,char *argv[])
{
    char line[MAXLINE];
    long lineno;
    int c,except=0,number=0,found=0;
    while(--argc>0&&(*++argv)[0]=='-')
    {
        while((c=*++argv[0]))
            switch (c)
            {
                case 'x':except=1;break;
                case 'n':number=1;break;
                default:
                    printf("find:illegal option %c\n",c);
                    argc=0;
                    found=-1;
                    break;    
            }

    }
    if(argc!=1)
        printf("Usage:find -x -n pattern\n");
    else
        while(getline_p(MAXLINE,line)>0)
        {
            ++lineno;
            if((strstr(line,*argv)!=NULL)!=except)
            {
                if(number)
                    printf("%ld:",lineno);
                printf("%s",line);
                ++found;
            }
        }
    return found;
}

void expr_p(int argc,char *argv[])
{
    char s[MAXLINE];
    double op2;
    while(--argc>0)
    {
        ungets(" ");
        ungets(*++argv);
        switch(getop(s))
        {
            case '0':push(atof_f(s));break;
            case '+':push(pop()+pop());break;
            case '-':op2=pop();push(pop()-op2);break;
            case '*':push(pop()*pop());
            case '/':op2=pop();
                    if(op2!=0) push(pop()/op2);break;
           default:printf("error:unknown command %s\n",s);
           argc=1;
           break;
        }
    }
    printf("\t%.8g\n",pop());
    return ;
}

int tabpos_p(int pos,char *tab)
{
    if(pos>MAXLINE)
        return YES;
    else
        return tab[pos];
}

void settab_p(int argc,char *argv[],char *tab)//init tab array
{
   int pos,i;
   if(argc<=1)
   {
        for(i=1;i<=MAXLINE;++i)
            if(i%TABINC==0)
                tab[i]=YES;
            else
                tab[i]=NO;
   }else {
        for(i=1;i<=MAXLINE;++i)
            tab[i]=NO;
        while(--argc){
            pos=atoi_p(*++argv);
            if(pos>0&&pos<=MAXLINE)
                tab[pos]=YES;
        }
   }
}

void entab_p(char *tab)
{
   int pos,c;
   int nb=0;
   int nt=0;
   for(pos=1;(c=getchar())!=EOF;++pos)
   {
        if(c==' ')
        {
            if(tabpos_p(pos,tab)==NO)
                ++nb;
            else
            {
                ++nt;
                nb=0;
            };
        }else {
            for(;nt>0;--nt)
                putchar('\t');
            if(c=='\t')
                nb=0;
            else
                for(;nb>0;--nb)
                    putchar(' ');
            putchar(c);
            if(c=='\n')
                pos=0;
            else if(c=='\t')
                while(tabpos_p(pos,tab)!=YES)
                    ++pos;//同步列号
        }
    }
}

void esettab(int argc,char *argv[],char *tab)
{
    int i,inc,pos;
    if(argc<=1){
        for(i=1;i<=MAXLINE;++i){
            if(i%TABINC==0)
                tab[i]=YES;
            else
                tab[i]=NO;
        }
    }else if(argc==3&&*argv[1]=='-'&&*argv[2]=='+'){
        pos=atoi_p(&(*++argv)[1]);
        inc=atoi_p(&(*++argv)[1]);
        for(i=1;i<=MAXLINE;++i)
        {
            if(i!=pos)
                tab[i]=NO;
            else
            {
                tab[i]=YES;
                pos+=inc;
            }
        }
    }else {
        for(i=1;i<=MAXLINE;++i)
            tab[i]=NO;
        while(--argc>0)
        {
            pos=atoi_p(*++argv);
            if(pos>0&&pos<=MAXLINE)
                tab[pos]=YES;
        }
    }

}

#define DEFLINES 10 /*default of lines to print*/
#define LINES 100 /*max of lines to print*/
#define MAXLEN 100/*max length of an input line*/
void error_p(const char *s)
{
    printf("%s\n",s);
    exit(0);
}
void tail_p(int argc,char *argv[])
{
    char *p;
    char *buf;
    char *bufend;
    char line[MAXLINE];
    char *lineptr[LINES];
    int first,n,nlines,last,len,i;
    first=0,last=0,nlines=0;
    if(argc==1)
        n=DEFLINES;
    else if (argc==2&&(*++argv)[0]=='-') 
        n=atoi_p(argv[0]+1);
    else
        error_p("Usage: tail [-n]");
    if((p=buf=malloc(LINES*MAXLINE))==NULL)
        error_p("malloc error!");
    if(n < 1 || n > LINES)
        n = LINES;
    for(i=0;i<LINES;++i)
        lineptr[i]=NULL;
    bufend=buf+LINES*MAXLINE;
    while((len=getline_p(MAXLINE, line))>0)
    {
        if(p+len+1>=bufend)
            p=buf;
        lineptr[last]=p;
        strcpy_p(lineptr[last],line);
        if(++last>=LINES)
            last=0;
        p+=len+1;
        ++nlines;
    }
    if(n>nlines)
        n=nlines;
    first=last-n;
    if(first<0)
        first+=LINES;
    for(i=first;n-->0;i=(i+1)%LINES)
        printf("%s",lineptr[i]);
    return ;
}
void qsort_pp(void *v[],int left,int right,int(*comp)(void *,void *))
{
    int i,last;
    if(left>=right)
        return ;
    swap_p(v,left,(left+right)/2);
    last=left;
    for(i=left+1;i<=right;++i)
        if((*comp)(v[i],v[left])<0)
            swap_p(v,++last,i);
    swap_p(v,left,last);
    qsort_pp(v, left,last-1,comp);
    qsort_pp(v, last+1,right,comp);
}
int numcmp_p(const char *s1,const char *s2)
{
    double v1,v2;
    v1=atof_f(s1);
    v2=atof_f(s2);
    if(v1<v2)
        return -1;
    else if(v1>v2) 
        return 1;
    else
        return 0;
}

#define MAXTOKEN 100
enum {NAME,PARENS,BRACKETS};
static char token[MAXTOKEN];
static char name[MAXTOKEN];
static char datatype[MAXTOKEN];
static char out[1000];
static int tokentype;

int gettoken(void)
{
    int c;
    char *p=token;
    while ((c=getch())==' '||c=='\t') 
        ;
    if(c=='(')
    {
        if((c=getch())==')'){
            strcpy_p(token,"()");
            return tokentype=PARENS;
        }
        else{
            ungetch(c);
            return tokentype='(';
        }
    }else if(c=='['){
        for(*p++=c;(*p++=getch())!=']';)
            ;
        *p='\0';
        return BRACKETS;
    }else if(isalpha(c)){
        for(*p++=c;isalnum(c=getch());)
            *p++=c;
        *p='\0';
        ungetch(c);
        return tokentype=NAME;
    }else 
        return tokentype=c;
}

void dcl(void)
{
    int ns;
    ns=0;
    for(;gettoken()!='*';)
        ++ns;
    dirdcl();
    while(ns-->0)
        strcpy_p(out,"pointer to");
}

void dirdcl(void)
{
    int type;
    if(tokentype=='(')
    {
        dcl();
        if(tokentype!=')')
            error_p("error:missing )\n");
    }else if(tokentype==NAME)
        strcpy_p(name,token);
    else
        error_p("error: expected name of (dcl) \n");
    while((type=gettoken())==PARENS||type==BRACKETS)
        if(type==PARENS)
            strcpy_p(out," function returning");
        else{
            strcpy_p(out," array");
            strcpy_p(out, token);
            strcpy_p(out, " of");
        };
}

char *strdup_p(const char *s)
{
    char *p;
    p=(char *)malloc(strlen_p(s)+1);
    if(p!=NULL)
        strcpy_p(p,s);
    return p;
}