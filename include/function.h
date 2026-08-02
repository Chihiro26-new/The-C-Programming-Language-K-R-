#ifndef FUNCTION_H_
#define FUNCTION_H_

#ifdef __cplusplus
extern "C" {
#endif

int atoi_f(char s[]);
int getop(char s[]);
void ungetch(int c);
int getch(void);
void push(double f);
double pop(void);
double atof_f(const char s[]);
double atof_plus(char s[]);
void ungets(char s[]);
int getline_fu(char s[],int lim);
#ifdef __cplusplus
}

#endif 




#endif