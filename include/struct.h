#ifndef _STRUCT_H_
#define _STRUCT_H_

#define  NKEYS 1000
struct key{
    char *word;
    int count;
};
struct point{
    int x;
    int y;
};  

struct rect{
    struct point pt1;
    struct point pt2;
};

struct tnode{
    int count;
    char *word;
    int match;
    struct linklist *lines;
    struct tnode *right;
    struct tnode *left;
};
struct linklist
{
    int lnum;
    struct linklist *ptr;
};
struct nlist
{
    struct nlist *next;
    char *name;//定义名称
    char *defn;//替换文本
};

#ifdef __cplusplus
extern "C" {
#endif
int comment(void);
int getword_s(char *word,int lim);
int binsearch_s(char *word,struct key tab[],int n);
int compare_s(char *s,struct tnode *p,int num,int *found);
struct tnode *addtree(struct tnode*p,char *w,int num,int *found);
struct tnode *talloc(void);
void addln(struct tnode *p,int linenum);
void treeprint(struct tnode *p);
int noiseword(char *w);
unsigned hash(const char *s);
struct nlist *lookup(const char *s);
struct nlist * install(const char *name,const char *defn);
void undef(const char *name);
void skipblanks();
void getdef();
#ifdef __cplusplus
}

#endif 


#endif