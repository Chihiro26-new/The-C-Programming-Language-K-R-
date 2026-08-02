#include "struct.h" 
#include "function.h"
#include "pointer.h"
#include <alloca.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum{NO,YES};
int binsearch_s(char *word,struct key tab[],int n)
{
    int high,low,mid;
    int cond;
    low=0;
    high=n-1;
    while(low<=high)
    {
        mid=(low+high)/2;
        if((cond=strcmp_p(word,tab[mid].word))<0)
            high=mid-1;
        else if(cond>0)
            low=mid+1;
        else
            return mid;
    }
    return -1;
}


int getword_s(char *word,int lim)
{
    int c,d;
    char *w=word;
    while((c=getch())==' '||c=='\t')
        ;
    if(c!=EOF)
        *w++=c;
    if(isalpha(c)||c=='#'||c=='_')
    {
        for(;--lim>0;++w)
        {
            if(!isalnum(*w=getch())&&*w!='_')
            {
                ungetch(*w);
                break;
            }
        }
    }else if (c=='\''||c=='"')
    {
        for(;--lim>0;++w)
        {
            if((*w=getch())=='\\')//eg.转义字符'\n'
                *++w=getch();
            else if(*w==c)
            {
                ++w;
                break;
            }else if(*w==EOF)
                break;
        }
    }else if(c=='/')
    {
        if((d=getch())=='*')
            c=comment();
        else
            ungetch(d);
    }
    *w='\0';
    return c;
}
int comment(void)
{
    int c;
    while((c=getch())!=EOF)
    {
        if(c=='*')
        {
            if((c=getch())=='/')
                break;
            else
                ungetch(c);
        }
    }
    return c;
}


struct key *binsearch(char *word,struct key *tab,int n)
{
    int cond;
    struct key*low=&tab[0];
    struct key*high=&tab[n];
    struct key*mid;
    while(low<high)
    {
        mid=low+(high-low)/2;
        if((cond=strcmp_p(word,mid->word))<0)
            high=mid;
        else if (cond>0)
            low=mid+1;
        else
            return mid;
    }
    return NULL;
}
struct tnode *talloc(void)
{
    return (struct tnode*)malloc(sizeof(struct tnode));
}
struct tnode *addtree(struct tnode*p,char *w,int num,int *found)
{
    int cond;
    if(p==NULL)
    {
        p=talloc();
        p->word=strdup_p(w);
        p->match=*found;
        p->count=1;
        p->lines=NULL;
        p->left=p->right=NULL;
   
    }else if((cond=strcmp_p(w,p->word))<0)
        p->left=addtree(p->left,w,num,found);
    else if(cond>0)
        p->right=addtree(p->right,w,num,found);
    else
        addln(p,num);
    return p;
}
void treeprint(struct tnode *p)
{
    struct linklist*temp;
    if(p!=NULL)
    {
        treeprint(p->left);
        printf("%10s: ",p->word);
        for(temp=p->lines;temp!=NULL;temp=temp->ptr)
            printf("%4d ",temp->lnum);
        putchar('\n');
        treeprint(p->right);
    }
}
int compare_s(char *s,struct tnode *p,int num,int *found)
{
    char *t=p->word;
    int i;
    for(i=0;*s==*t;++s,++i,++t)
        if(*s=='\0')
            return 0;
    if(i>=num)
    {
        p->match=YES;
        *found=YES;
    }
    return *s-*t;
}
struct linklist *lalloc(void)
{
    return (struct linklist*)malloc(sizeof(struct linklist));
}
void addln(struct tnode *p,int linenum)
{
     struct linklist *temp = p->lines;
    if (temp == NULL) {
        if((p->lines = lalloc())==NULL)
            return;
        p->lines->lnum = linenum;
        p->lines->ptr = NULL;
        return;
    }
    while (temp != NULL) {
        if (temp->lnum == linenum)
            return;
        if (temp->ptr == NULL)
            break;
        temp = temp->ptr;
    }
    if((temp->ptr = lalloc())==NULL)
        return;
    temp = temp->ptr;
    temp->lnum = linenum;
    temp->ptr = NULL;
}


int noiseword(char *w)
{
    static char *nw[]={
        "a","an","and","are","in","is",
        "of","or","that","the","this","to"
    };
    int cond,mid;
    int low=0;
    int high=sizeof(nw)/sizeof(char*);
    while(low<high)
    {
        mid=(low+high)/2;
        if((cond=strcmp_p(w, nw[mid]))<0)
            high=mid;
        else if(cond>0)
            low=mid+1;
        else
            return mid;
    }
    return -1;
}

#define HASHSIZE 101
static struct nlist *hashtab[HASHSIZE];
unsigned hash(const char *s)
{
    unsigned hashval;
    for(hashval=0;*s!='\0';++s)
        hashval=*s +31*hashval;
    return hashval%HASHSIZE;
}
struct nlist *lookup(const char *s)
{
    struct nlist *np;
    for(np=hashtab[hash(s)];np!=NULL;np=np->next)
        if(strcmp_p(s,np->name)==0)
            return np;
    return NULL;
}

struct nlist * install(const char *name,const char *defn)
{
    struct nlist *np;
    unsigned hashval;
    if((np=lookup(name))==NULL)
    {
        np=(struct nlist*)malloc(sizeof(struct nlist));
        if(np==NULL||((np->name)=strdup_p(name))==NULL)
            return NULL;
        hashval=hash(name);
        np->next=hashtab[hashval];
        hashtab[hashval]=np;
    }else 
        free((void*)np->defn);
    if(((np->defn)=strdup_p(defn))==NULL)    
        return NULL;
    return np;
}

void undef(const char *name)
{
    struct nlist *prev,*np;
    prev=NULL;
    int h;
    h=hash(name);
    for(np=hashtab[h];np!=NULL;np=np->next)
    {
        if(strcmp_p(name, np->name)==0)
            break;
        prev=np;
    }
    if(np!=NULL){
        if(prev==NULL)
        hashtab[h]=np->next;
        else
        prev->next=np->next;
    }
    free((void*)np->defn);
    free((void*)np->name);
    free((void*)np);
}
void error_s(int c,const char *s)
{
    printf("error: %s\n",s);
    while(c!=EOF&&c!='\n')
        c=getch();
}
#define MAXWORD 100
void skipblanks()
{
    int c;
    while((c=getch())==' '||c=='\t')
        ;
    ungetch(c);
}
void getdef()
{
    int c,i;
    char def[MAXWORD],dir[MAXWORD],name[MAXWORD];
    skipblanks();
    if(!isalpha(getword_s(dir,MAXWORD)))
        error_s(dir[0],"getdef:expecting a directive after #");
    else if(strcmp_p(dir,"define")==0)
    {
        skipblanks();
        if(!isalpha(getword_s(name,MAXWORD)))
            error_s(name[0],"getdef: non-alpha -name expected");
        else
        {
            skipblanks();
            for(i=0;i<MAXWORD;++i)
                if((def[i]=getch())==EOF||def[i]=='\n')
                    break;
            def[i]='\0';
            if(i<=0)
                error_s('\n',"getdef; incomplete define");
            else 
                install(name, def);
        };
    }else if(strcmp_p(dir,"undef")==0)
    {
        skipblanks();
        if(!isalpha(getword_s(name,MAXWORD)))
            error_s(name[0],"getdef : non-alpha in undef");
        else
            undef(name);
    }else {
        error_s(dir[0],"getdef: expecting a directive after #");
    }
}
