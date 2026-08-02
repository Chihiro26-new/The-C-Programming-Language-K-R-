#ifndef _UNIX_H_
#define _UNIX_H_
#define EOF_U (-1)
#define NULL_U 0
#define BUFSIZ_U 1024
#define OPEN_MAX 20
typedef struct _iobuf
{
	int cnt;//剩余字符数
	char *ptr;//下一个字符位置
	char *base;//缓冲区的位置
	int flag;//文件访问模式
	int fd;//文件描述符
}FILE_U;
extern FILE_U _iob_u[OPEN_MAX];
#define stdin_u (&_iob_u[0])
#define stdout_u (&_iob_u[1])
#define stderr_u (&_iob_u[2])
enum _flags_u
{	
	_READ_U =01,/*以读方式打开*/
	_WRITE_U =02,/*以写方式打开*/
	_UNBUF_U =04,/*不对文件缓冲*/
	_EOF_U=010,/*文件末尾*/
	_ERR_U=020/*错误*/
};


#define feof_u(p) (((p)->flag&_EOF_U)!=0)
#define ferror_u(p) (((p)->flag&_ERR_U)!=0)
#define fileno_u(p) ((p)->fd)


#define getc_u(p) (--(p)->cnt>=0\
				?(unsigned char)*(p)->ptr++:_filebuf_u(p))
#define putc_u(x,p) (--(p)->cnt>=0\
				?*(p)->ptr++=(x):_flushbuf_u((x),p))

#define getchar_u () getc_u(stdin_u)
#define putchar_u(x) putc_u((x),stdout_u)
#define PERMS 0666//权限位
#define NAME_MAX 14
typedef struct
{
	long ino;//i结点编号
	char name[NAME_MAX+1];//文件名
}Dirent_U;//用户结构 目录项
typedef struct
{
	int fd;
	Dirent_U d;
}DIR_U;//目录文件
#ifndef DIRSIZ_U
#define DIRSIZ_U 14
#endif
typedef unsigned short ino_t_u ;
struct direct_u
{
	ino_t_u d_ino;
	char d_name[DIRSIZ_U];
};//目录项结构

/*memory*/
typedef long Align_u;
union header_u
{
	struct
	{
		union header_u *ptr;/*空闲链表中的下一块*/
		unsigned size;/*本块大小*/
	}s; 
	Align_u x;
};
typedef union header_u Header_u;

#ifdef __cplusplus
extern "C" {
#endif
void cat_u(int argc,char *argv[]);
void filecopy_u(int ifp,int ofp);
int getchar_un();
int getchar_u_array();
FILE_U *fopen_u(const char *name,const char *mode);
int _filebuf_u(FILE_U *);
int _flushbuf_u(int,FILE_U*);
DIR_U *opendir_u(const char *dirname);
Dirent_U*readdir_u(DIR_U*dp);
void closedir_u(DIR_U*dp);
void dirwalk_u(const char *dir,void(*fcn)(const char *));
unsigned bfree(char *p,unsigned n);
void *calloc_u(unsigned n,unsigned size);
void* malloc_u(unsigned nbytes);
static Header_u *morecore_u(unsigned nu);
void free_u(void*ap);
#ifdef __cplusplus
}
#endif 
#endif