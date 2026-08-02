#include "first.h"
#include <stdio.h>
#define TABINC 8
#define IN 1
#define OUT 0
#define  MAXCOL 100
static char line[MAXCOL];
void tmp_convert(float farh)
{
    const int UPPER=300,LOWER=0,STEP=20;
    float celsius;
     if (farh > UPPER) {
        // 输入超过上限，报错
        printf("%.0f °F: error data!\n", farh);
        return;
    }
    printf("%10s %7s\n", "Fahrenheit", "Celsius");
    for (; farh >= LOWER; farh -= STEP) {
        float celsius = (5.0f / 9.0f) * (farh - 32.0f);
        printf("%-10.0f %-7.1f\n", farh, celsius);
    }
}
void count_space()
{
    int nw=0,nt=0,nb=0,c;
    while((c=getchar())!=EOF)
    {
        if(c==' ')
            ++nb;
        if(c=='\t')
            ++nt;
        if(c=='\n')
            ++nw;
    }
    printf("%d spaces.",nb);
        printf("%d tabs.",nt);
            printf("%d newlines.",nw);

}
void test1_9()
{
    int c;
    int lastc = '\0';
    while((c=getchar())!=EOF){
        if(c!=' '||lastc!=' ')
            putchar(c);
        lastc=c;
    }
}

void test1_10()
{
    int c;
    while((c=getchar())!=EOF)
    {
        if(c=='\t')
            printf("\\t");
        else if(c=='\b')
            printf("\\b");
        else if(c=='\\')
            printf("\\\\");
        else
            putchar(c);
    }
}


void test1_11(void)
{
    int status,c;
    status=OUT;
    while((c=getchar())!=EOF)
    {
        if(c==' '||c=='\t'||c=='\n')
        {
            if(status==IN)
            {
                putchar('\n');
                status=OUT;
            }
        }else if(status==OUT)
        {
            status=IN;
            putchar(c);
        }else
            putchar(c);
    }
}


void print_word(void)
{
    int state=OUT;
    const int MAXWORDS=15;
    int wl[MAXWORDS+1];
    int c,i;
    int nc = 0;          // current word length
    int overflow = 0;    // count of words longer than MAXWORDS
    for(i=0;i<=MAXWORDS;++i)
        wl[i]='\0';
    while((c=getchar())!=EOF)
    {
        if(c==' '||c=='\n'||c=='\t')
        {
            if(state==IN)
            {
                if(nc>0&&nc<=MAXWORDS)
                    ++wl[nc];
                else
                    ++overflow;
            }
            nc=0;
            state=OUT;
        }else if(state==OUT)
        {
            state=IN;
            nc=1;
        }else
            ++nc;
    }

    if (state == IN) {
        if (nc <= MAXWORDS) {
            wl[nc]++;
        } else {
            overflow++;
        }
    }

    int maxvalue = 0;
    for (int i = 1; i <= MAXWORDS; i++) {
        if (wl[i] > maxvalue) {
            maxvalue = wl[i];
        }
    }

    // Print vertical histogram
    for (int row = maxvalue; row >= 1; row--) {
        for (int len = 1; len <= MAXWORDS; len++) {
            if (wl[len] >= row) {
                printf("  *");
            } else {
                printf("   ");
            }
        }
        putchar('\n');
    }

    for (int len = 1; len <= MAXWORDS; len++) {
        printf("%3d", len);
    }
    putchar('\n');  

    if (overflow > 0) {
        printf("Overflow: %d words longer than %d characters.\n", overflow, MAXWORDS);
    }
}

int getline_f(char s[],int lim)
{
    int c,i=0,j=0;
    while((c=getchar())!=EOF&&c!='\n'){
        if(j<lim-1)
            s[j++]=c;
        ++i;
    }
    if (c == '\n') {
        if (j < lim - 1) 
            s[j++] = '\n';
        i++;  
    }

    s[j] = '\0';  
    return i;  
}

void copy_f(char s[],char t[])
{
    int i=0;
    while((s[i]=t[i])!='\0')
        i++;
}

int remove_f(char s[])
{
    int i=0;
    while(s[i]!='\0'&&s[i]!='\n')
        ++i;
    --i;
    if(i<0)
        return -1;
    while(i>=0&&(s[i]==' '||s[i]=='\t'))
        --i;
    s[++i]='\n';
    s[++i]='\0';
    return i;
}


void reverse_f(char s[])
{
    int i,j;
    char temp;
    i=0;
    while(s[i]!='\0')
        ++i;
    if(i==0)
        return;
    --i;
    if(s[i]=='\n')
        --i;
    if(i<0)
        return;
    j=0;
    while(j<i)
    {
        temp=s[j];
        s[j]=s[i];
        s[i]=temp;
        ++j;
        --i;
    }
}

void detab_f()
{
    int c,pos,nb;
    pos=1,nb=0;//pos=cow 
    while((c=getchar())!=EOF)
    {
        if(c=='\t')
        {
            nb=TABINC-(pos-1)%TABINC;
            while(nb-->0)
            {
                putchar(' ');
                ++pos;   
            }
        }else if(c=='\n')
        {
            putchar(c);
            pos=1;
        }else
        {
            putchar(c);
            ++pos;
        }
    }
}

void entab_f(void)
{
    int c,nb,nt,pos;
    nb=0,nt=0,pos=1;
    for(;(c=getchar())!=EOF;++pos)
        if(c==' '){
            if(pos%TABINC!=0)
                ++nb;
            else{   
                nb=0;
                ++nt;
            }
        }else{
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
                pos=pos+(TABINC-(pos-1)%TABINC)-1;
        }
}


void printl(int pos)
{
    int i=0;
    for(;i<pos;++i)
        putchar(line[i]);
    if(pos>0)
        putchar('\n');
}

int findblank(int end)
{
    int i = end - 1;
    while (i > 0 && line[i] != ' ' && line[i] != '\t')
        --i;
    if (line[i] == ' ' || line[i] == '\t')
        return i + 1;          
    else
        return end;          
}


int get_segment_end(int start)
{
    int col = 0;
    int i = start;

    while (line[i] != '\0' && line[i] != '\n' && col < MAXCOL) {
        if (line[i] == '\t')
            col += TABINC - (col % TABINC);
        else
            col++;
        i++;
    }

    /* 如果刚好在 MAXCOL 处结束，且没超，就返回 i */
    if (col <= MAXCOL)
        return i;
    else
        return i - 1;  /* 实际上不会发生，因为循环条件已限制 */
}

void fold_line(void)
{
    int start = 0;
    int len = 0;
    /* 先求行长度（不含 \n） */
    while (line[len] != '\0' && line[len] != '\n')
        ++len;

    while (start < len) {
        int end = get_segment_end(start);   /* 视觉上不超过 MAXCOL 的最大 end */

        /* 如果这段整体没超 MAXCOL，直接输出 */
        if (end >= len) {
            printl(len);
            break;
        }/*""*/

        /* 否则尝试智能折行 */
        int break_pos = findblank(end);

        /* 如果 findblank 返回的位置超出当前段（说明没找到空白），就硬切 */
        if (break_pos >= end) {
            /* 强制在 MAXCOL 视觉位置对应的字符处切 */
            /* 但我们已经知道 end 是视觉不超过 MAXCOL 的最大位置 */
            printl(end);
            start = end;
        } else {
            printl(break_pos);
            start = break_pos;
        }
    }
}


void in_comment(void)
{
    
    int c,d;
    c=getchar();
    d=getchar();
    while(c!='/'||d!='*')
    {
        if(d==EOF)
            return ;
        c=d;
        d=getchar();
    }
}
void echo_quote(int c)
{
    int d;
    putchar(c);
    while((d=getchar())!=c)
    {
         if (d == EOF) {
            // 可选：报错或直接退出
            return;
        }
        putchar(d);
        if(d=='\\'){
            d=getchar();
            if(d==EOF) return ;
            putchar(d);
        }
    }
    putchar(d);
}

void rcomment(int c)
{
     int d;
    if (c == '/') {
        d = getchar();
        if (d == '*') {
            in_comment();          
        } else if (d == '/') {
            while ((d = getchar()) != '\n' && d != EOF)
                ; 
            if (d == '\n')
                putchar(d); 
        } else {
            putchar(c);
            if (d != EOF) putchar(d);
        }
    } else if (c == '\'' || c == '"') {
        echo_quote(c);
    } else {
        putchar(c);
    }
}