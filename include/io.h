#ifndef  _IO_H_
#define  _IO_H_
#include <stdio.h>
#ifdef __cplusplus
extern "C" {
#endif
void fpat_i(FILE *fp,const char *fname,char *pattern,int except,int number);
void filecomp_i(FILE*fp1,FILE *fp2);
int fputs_i(const char *s,FILE *iop);
int getline_i(char *line,int max);
char *fgets_i(char *s,int n,FILE *iop);
void cat_i(int argc,char *argv[]);
void filecopy_i(FILE *ifp,FILE *ofp);
int getop_i(char s[]);
#ifdef __cplusplus
}

#endif 

#endif