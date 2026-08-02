#ifndef _POINTER_H_
#define _POINTER_H_
#ifdef __cplusplus
extern "C" {
#endif
void swap_p(void*v[],int i,int j);
void qsort_p(char *v[],int left,int right);
void qsort_pp(void *v[],int left,int right,int(*comp)(void *,void *));
int numcmp_p(const char *s1,const char *s2);
int getint(int *pn);
int getfloat(float *pn);
int strlen_p(const char *);
char *alloc_p(int n);
void afree_p(char *p);
void strcpy_p(char *s,const char *t);
int strcmp_p(const char *s,const char *t);
void strcat_p(char *s,const char *t);
int strend_p(const char *s,const char *t);
void strncpy_p(char *s,const char *t,int n);
void strncat_p(char *s,const char *t,int n);
int strncmp_p(const char *s,const char *t,int n);
int getline_p(int lim,char *s);
int atoi_p(const char *s);
void reverse_p(char *s);
char* itoa_p(char *s,int n);
int strindex_p(const char *s,const char *t);
int readlines(char *lineptr[],int maxlines);
void writelines(char *lineptr[],int nlines,int decr);
void swap_p(void*v[],int i,int j);
void qsort_p(char *v[],int left,int right);
int find_p(int argc,char *argv[]);
void expr_p(int argc,char *argv[]);
void entab_p(char *tab);
void esettab(int argc,char *argv[],char *tab);
void tail_p(int argc,char *argv[]);
void qsort_pp(void *v[],int left,int right,int(*comp)(void *,void *));
void dcl(void);
void dirdcl(void);
char *strdup_p(const char *s);
void error_p(const char *s);
int gettoken(void);
#ifdef __cplusplus
}

#endif 
#endif