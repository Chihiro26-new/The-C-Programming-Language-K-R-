#include "io.h"
#include <ctype.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include "pointer.h"
#define MAXLINE 100
#define OCTLEN 6
int inc_i(int pos,int n)
{
    if(pos+n<MAXLINE)
        return pos+n;
    else{
        putchar('\n');
        return n;
    }
}
void test_7_2(int argc,char *argv[])
{
    int c,pos;
    pos=0;
    while((c=getchar())!=EOF)
    {
        if(c == '\n') {
            putchar('\n');
            pos = 0;
        }else if (iscntrl(c) || c==' ') {
            pos = inc_i(pos, OCTLEN);
            printf(" \\%03o", c);
        } else {
            pos = inc_i(pos, 1);
            putchar(c);
        }
    }
}
#define LOCALFMT 100
void miniprintf(char *fmt,...)
{
    va_list ap;//参数指针
    char *sval,*p;
    char localfmt[LOCALFMT];
    int i;
    int ival;
    double dval;
    unsigned uval;
    va_start(ap, fmt);
    for(p=fmt;*p;++p)
    {
        if(*p!='%')
        {
            putchar(*p);
            continue;
        }
        i=0;
        localfmt[i++]='%';
        while (*(p+1) && !strchr("diouxXfegcsp", *(p+1)))
            localfmt[i++]=*++p;
        localfmt[i++]=*++p;
        localfmt[i]='\0';
        switch (*p) 
        {
            case 'd':
            case 'i':
                ival=va_arg(ap,int);
                printf(localfmt,ival);
                break;
            case 'x':
            case 'X':
            case 'o':
            case 'u':
                uval=va_arg(ap,unsigned);
                printf(localfmt,uval);
                break;
            case 'f':
                dval=va_arg(ap,double);
                printf(localfmt,dval);
                break;
            case 's':
                sval=va_arg(ap,char*);
                printf(localfmt,sval);
                break;
            default:
                printf("%s",localfmt);
                break;
        }
    }
    va_end(ap);
}

void miniscanf(char *fmt,...)
{
    va_list ap;
    char *p,*sval;
    char localfmt[LOCALFMT];
    int c,i,*ival;
    double *dval;
    unsigned *uval;
    i=0;
    va_start(ap,fmt);
    for(p=fmt;*p;++p)
    {
        if(*p!='%')
        {
            putchar(*p);
            continue;
        }
        localfmt[i++]='%';
        while(*(p+1)&&!strchr("diouxXfegcsp", *(p+1)))
            localfmt[i++]=*++p;
        localfmt[i++]=*++p;
        localfmt[i]='\0';
        switch (*p) 
        {
            case 'd':
            case 'i':
                ival=va_arg(ap,int*);
                scanf(localfmt,ival);
                break;
            case 'x':
            case 'X':
            case 'o':
            case 'u':
                uval=va_arg(ap,unsigned *);
                scanf(localfmt,uval);
                break;
            case 'f':
                dval=va_arg(ap,double *);
                scanf(localfmt,dval);
                break;
            case 's':
                sval=va_arg(ap,char *);
                scanf(localfmt,sval);
                break;
            default:
                printf("%s", localfmt);
                break;
        }
        i=0;
    }
}
#define NUMBER '0'
int getop_i(char s[])
{
    int rc;
    char c;
    float f;
    while((rc=scanf("%c",&c))!=EOF)
        if((s[0]=c)!=' '&&c!='\t')
            break;
    s[1]='\0';
    if(rc==EOF)
        return EOF;
    else if(!isdigit(c)&&c!='.')
        return c;
    ungetc(c,stdin);
    scanf("%f",&f);
    sprintf(s,"%f",f);
    return NUMBER;
}

void filecopy_i(FILE *ifp,FILE *ofp)
{
    int c;
    while((c=getc(ifp))!=EOF)
        putc(c,ofp);
}

void cat_i(int argc,char *argv[])
{
    FILE *fp;
    char *prog=argv[0];
    if(argc==1)
        filecopy_i(stdin,stdout);
    else
        while(--argc>0)
            if((fp=fopen(*++argv,"r"))==NULL)
            {
                printf("cat: can't open %s\n",*argv);
                exit(1);
            }else {
                filecopy_i(fp,stdout);
                fclose(fp);
            }
    if(ferror(stdout))
    {
        fprintf(stdout,"%s:error writing stdout\n",prog);
        exit(2);
    }
}

char *fgets_i(char *s,int n,FILE *iop)
{
   register char *cs;
   register int c;
   cs=s;
   while(--n>0&&(c=getc(iop))!=EOF)
        if((*cs++=c)=='\n')
            break;
    *cs='\0';
    return (c==EOF&&cs==s)?NULL:s;
}
int fputs_i(const char *s,FILE *iop)
{
    int c;
    while((c=*s++))
        putc(c,iop);
    return ferror(iop)?EOF:1;
}
int getline_i(char *line,int max)
{
    if(fgets(line,max,stdin)==NULL)
        return 0;
    else 
        return strlen_p(line);
}

void filecomp_i(FILE*fp1,FILE *fp2)
{
    char line1[MAXLINE];
    char line2[MAXLINE];
    char *lp1,*lp2;
    do {
        lp1=fgets_i(line1,MAXLINE,stdin);
        lp2=fgets_i(line2,MAXLINE,stdin);
        if(lp1==line1&&lp2==line2){
            if(strcmp_p(lp1, lp2)!=0)
            {
                printf("first difference in line\n%s\n",line1);
                lp1=lp2=NULL;
            }
        }else if(lp1!=line1&&lp2==line2)
            printf("end of first file at line\n%s\n",line2);
        else if(lp1==line1&&lp2!=line2)
            printf("end of second file at line\n%s\n",line1);
    }while(lp1==line1&&lp2==line2);
}


void fpat_i(FILE *fp,const char *fname,char *pattern,int except,int number)
{
    char line[MAXLINE];
    long lineno=0;
    while((fgets_i(line,MAXLINE,fp))!=NULL)
    {
        ++lineno;
        if((strstr(line,pattern)!=NULL)!=except)
        {
            if(*fname)
                printf("%s - ",fname);
            if(number)
                printf("%ld: ",lineno);
            printf("%s",line);
        }
    }
}