#include <cctype>
#include <stdio.h>
#include "struct.h"
#include "unix.h"
#include "function.h"
#include <stdlib.h> 
#include "first.h"
#include <math.h>
#include "pointer.h"
#include "unix.h"
#include "io.h"
#include <time.h>
#define  MAXOP 100
#define MAXLINES 1000
#define NUMERIC 1
#define DECR 2
#define FOLD 4
#define DIR  8
#define LINES 100
char *lineptr[MAXLINES];
static char option=0;
int charcmp_p(const char *s,const char *t);
int main(int argc,char *argv[])
{      

    clock_t start, end;
    start = clock();
    cat_u(argc, argv); // 或 cat_i(argc, argv)
    end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Elapsed time: %f seconds\n", time_spent);
    return 0;











    // char pattern[MAXOP];
    // FILE *fp;
    // int c,except=0,number=0;   
    // while(--argc>0&&(*++argv)[0]=='-')
    // {
    //     while((c=*++argv[0])) 
    //     {
    //         switch (c) {
    //         case 'n':number=1;break;
    //         case 'x':except=1;break;
    //         default:
    //             printf("find: illegal option %c\n",c);
    //             argc=0;
    //             break;
    //         }
    //     }
    // }
    // if(argc>=1){
    //     strcpy_p(pattern,*argv);
    //     if(pattern[0] == '\0') {
    //     fprintf(stderr, "find: empty pattern is not allowed\n");
    //     exit(1);
    //     }
    // }
    // else
    // {
    //     printf("Usage: find [-x] [-n] pattern [file ...]\n");
    //     exit(0);
    // }
    // if(argc==1)
    //     fpat_i(stdin,"",pattern,except,number);    
    // else
    //     while(--argc>0)
    //         if((fp=fopen(*++argv,"r"))==NULL)
    //         {
    //             fprintf(stderr,"find can't open %s\n",*argv);
    //         }else {
    //             fpat_i(fp,*argv,pattern,except,number);
    //             fclose(fp);
    //         }





    // int found=0;
    // int num=1;
    // char word[MAXOP];
    // struct tnode *root =NULL;
    // while(getword_s(word,MAXOP)!=EOF)
    // {
    //     if(isalpha(word[0])&&noiseword(word)==-1)
    //         root=addtree(root, word, num, &found);
    //     else if(word[0]=='\n')
    //         ++num;
    // }
    // treeprint(root);
    return 0;
    // char *lineptr[LINES];
    // int nlines;
    // int c,rc=0;
    // while(--argc>0&&(*++argv)[0]=='-')
    //     while((c=*++argv[0]))
    //         switch (c) {
    //             case 'f':option |=FOLD;break;
    //             case 'n':option |=NUMERIC;break;
    //             case 'r':option |=DECR;break;
    //             case 'd':option |=DIR;break;
    //             default:
    //                 printf("sort:illegal option %c\n",c);
    //                 argc=1;
    //                 rc=-1;
    //             break;
    //         }
    // if(argc)
    //     printf("Usage:sort -dfnr \n");
    // else
    //     if((nlines=readlines(lineptr,LINES))>0){
    //         if(option&NUMERIC)
    //             qsort_pp((void**)lineptr,0, nlines-1,
    //         (int(*)(void *,void *))numcmp_p);
    //         else if(option&FOLD)
    //             qsort_pp((void**)lineptr,0,nlines-1,
    //         (int(*)(void*,void*))charcmp_p);
    //         else
    //             qsort_pp((void **)lineptr,0, nlines-1,
    //         (int(*)(void*,void*))strcmp_p);
    //         writelines(lineptr,nlines,option&DECR);
    //     }else {
    //         printf("input too big to sort\n");
    //         rc=-1;
    //     }
    // return rc;
    // int type,i,var=0;
    // double varibale[26];
    // double op2,v;
    // char s[MAXOP];
    // for(i=0;i<26;++i)
    //     varibale[i]=0;
    // while((type=getop(s))!=EOF)
    // {
    //     switch(type)
    //     {
    //         case '0':push(atof_f(s));break;
    //         case '+':push(pop()+pop());break;
    //         case '-':op2=pop();push(pop()-op2);break;
    //         case '*':push(pop()*pop());break;
    //         case '/':
    //             op2=pop();
    //             if(op2!=0.0)push(pop()/op2);
    //             else printf("error :zero divisor\n");
    //             break;
    //         case '%':
    //             op2=pop();
    //             if(op2!=0.0)
    //                 push(fmod(pop(),op2));
    //             else
    //                 printf("error : zero divisor\n");
    //             break;
    //         case '=':
    //             pop();
    //             if(var>='A'&&var<='Z')
    //                 varibale[var-'A']=pop();
    //             else
    //                 printf("error: no variable name\n");
    //             break;
    //         case '\n':
    //             v=pop();
    //             printf("\t%.8g\n",v);
    //             break;
    //         default:
    //             if(type>='A'&&type<='Z')    
    //                 push(varibale[type-'A']);
    //             else if(type=='v')
    //                 push(v);
    //             printf("error: unknown command %s\n",s);
    //             break;
    //     }
    //     var=type;
    // }   



}
int charcmp_p(const char *s,const char *t)
{
    char a,b;
    int fold =(option&FOLD)?1:0;
    int dir=(option&DIR)?1:0;
    do {
        if(dir)
        {
            while(!isalnum(*s)&&*s!=' '&&*s!='\0')
                ++s;
            while(!isalnum(*t)&&*t!=' '&&*t!='\0')
                ++t;
        }
        a=fold?tolower(*s):*s;
        ++s;
        b=fold?tolower(*t):*t;
        ++t;
        if(a==b&&a=='\0')
            return 0;
    }while (a==b);
    return a-b;
}