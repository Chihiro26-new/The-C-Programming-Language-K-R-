#include "unix.h"
#include  <fcntl.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "pointer.h"
#include <unistd.h>
#include <stdio.h>
#include <dirent.h>
#include <sys/types.h>
FILE_U _iob_u[OPEN_MAX]=
{
	{0,(char *)0,(char *)0,_READ_U,0},
	{0,(char *)0,(char *)0,_WRITE_U,1},
	{0,(char *)0,(char *)0,_WRITE_U|_UNBUF_U,2,}
};
int getchar_un()
{
	char c;
	return (read(0,&c,1)==1)?(unsigned char)c:EOF;
}
int getchar_u_array()
{
	static char buf[BUFSIZ];
	static char *bufp=buf;
	static int n=0;
	if(n==0)
	{
		n=read(0,buf,sizeof buf);
		bufp=buf;
	}
	return(--n>=0)?(unsigned char)*bufp++:EOF;
}
void filecopy_u(int ifp,int ofp)
{
    int c;
	size_t n;
	char buf[BUFSIZ];
	while((n=read(ifp,buf,BUFSIZ))>0)
		if(write(ofp,buf,n)!=n)
			error_p("cat: write error");
}

void cat_u(int argc,char *argv[])
{
	char *prog=argv[0];
	int fd;
	if(argc==1)
		filecopy_u(STDIN_FILENO, STDOUT_FILENO);
	else
	 	while(--argc>0)
			if((fd=open(*++argv,O_RDONLY))==-1)
			{
				fprintf(stderr,"cat :can't open %s",*argv);
				exit(0);
			}else {
				filecopy_u(fd,STDOUT_FILENO);
				close(fd);
			}
}


FILE_U *fopen_u(const char *name,const char *mode)
{
	FILE_U *fp;
	int fd;
	if(*mode!='r'&&*mode!='w'&&*mode!='a')
		return NULL_U;
	for(fp=_iob_u;fp<_iob_u+OPEN_MAX;++fp)
		if((fp->flag&(_READ_U|_WRITE_U))==0)
			break;
	if(fp>=_iob_u+OPEN_MAX)
		return NULL_U;
	if(*mode=='w')
		fd=creat(name,PERMS);
	else if(*mode=='a'){
		if((fd=open(name,O_WRONLY,0))==-1)
			fd=creat(name,PERMS);
		lseek(fd,0L,SEEK_END);
	}else
		fd=open(name,O_RDONLY,0);
	if(fd==-1)
		return NULL_U;
	fp->base=NULL_U;
	fp->ptr=NULL_U;
	fp->cnt=0;
	fp->fd=fd;
	fp->flag=(*mode=='r')?_READ_U:_WRITE_U;
	return fp;
}

int _filebuf_u(FILE_U *fp)
{
	int bufsize;
	if((fp->flag&(_READ_U|_ERR_U|_EOF_U))!=_READ_U)
		return EOF_U;
	bufsize=fp->flag&_UNBUF_U?1:BUFSIZ_U;
	if(fp->base==NULL_U)
		if((fp->base=(char *)malloc(bufsize))==NULL_U)
			return EOF_U;
	fp->ptr=fp->base;
	fp->cnt=read(fp->fd,fp->ptr,bufsize);
	if(--fp->cnt<0)
	{
		if(fp->cnt==-1)
			fp->flag|=_EOF_U;
		else
		 	fp->flag|=_ERR_U;
		fp->cnt=0;
		return EOF_U;
	}
	return (unsigned char)*fp->ptr++;
}


int _flushbuf_u(int x, FILE_U *fp)
{
	unsigned nc;
	int bufsize;
	if(fp<_iob_u||fp>=_iob_u+OPEN_MAX)
		return EOF_U;
	if((fp->flag&(_WRITE_U|_ERR_U))!=_WRITE_U)
		return EOF_U;
	bufsize=(fp->flag&_UNBUF_U)?1:BUFSIZ_U;
	if(fp->base==NULL)
	{
		if((fp->base=(char *)malloc(bufsize))==NULL)
		{
			fp->flag|=_ERR_U;
			return EOF_U;
		}
	}else {
		nc=fp->ptr-fp->base;
		if(nc>0&&write(fp->fd,fp->base,nc)!=nc)
		{
			fp->flag|=_ERR_U;
			return EOF_U;
		}
	}
	fp->ptr=fp->base;
	*fp->ptr++=x;
	fp->cnt=bufsize-1;
	return x;
}


int fflush_u(FILE_U *fp)
{
	int rc = 0;
    int nc;

    if (fp < _iob_u || fp >= _iob_u + OPEN_MAX)
        return EOF_U;
	if (fp->flag & _WRITE_U) 
	{
		if (fp->base != NULL_U) 
		{
			nc = fp->ptr - fp->base;
			if (nc > 0 && write(fp->fd, fp->base, nc) != nc)
			{
				fp->flag |= _ERR_U;
				return EOF_U;
			}
		}
	}
    fp->ptr = fp->base;
    fp->cnt = (fp->flag & _UNBUF_U) ? 1 : BUFSIZ_U;
    return rc;
}


int fclose_u(FILE_U*fp)
{
	int rc;
	if((rc=fflush_u(fp))!=EOF_U)
	{
		if(fp->base!=NULL_U)
			free(fp->base);
		close(fp->fd);
		fp->ptr=NULL_U;
		fp->cnt=0;
		fp->base=NULL_U;
		fp->flag&=~(_READ_U|_WRITE_U);
	}
	return rc;
}
int fseek_u(FILE_U *fp,long offset,int origin)
{
	unsigned nc;
	long rc=0;
	if(fp->flag&_READ_U)
	{
		if(origin==SEEK_CUR)
			offset-=fp->cnt;
		lseek(fp->fd,offset,origin);
		fp->ptr=fp->base;
		fp->cnt=0;
	}else if(fp->flag&_WRITE_U)
	{
		nc=fp->ptr-fp->base;
		if(nc>0&&(write(fp->fd,fp->base,nc)!=nc))
			rc=-1;
		if(rc!=-1)
		{
			rc=lseek(fp->fd,offset,origin);
			fp->ptr=fp->base;
			fp->cnt=(fp->flag&_UNBUF_U)?1:BUFSIZ_U;
		}
	}
	return (rc==-1)?-1:0;
}


#define MAX_PATH 1024

DIR_U*opendir_u(const char*dirname){
	int fd;
	DIR_U*dp;
	struct stat stbuf;
	if((fd=open(dirname,O_RDONLY))==-1
	||fstat(fd,&stbuf)==-1
	||(stbuf.st_mode&S_IFMT)!=S_IFDIR
	||(dp=(DIR_U*)malloc(sizeof(DIR_U)))==NULL_U)
		return NULL_U;
	dp->fd=fd;
	return dp;
}
void closedir_u(DIR_U*dp)
{
	if(dp)
	{
		close(dp->fd);
		free(dp);
	}
}

Dirent_U*readdir_u(DIR_U*dp)
{
	static Dirent_U d;
	struct direct_u dirbuf;
	while(read(dp->fd,(char *)&dirbuf,sizeof(dirbuf))
	==sizeof(dirbuf))
	{
		if(dirbuf.d_ino==0)
			continue;
		d.ino=dirbuf.d_ino;
		strncpy_p(d.name,dirbuf.d_name,DIRSIZ_U);
		d.name[DIRSIZ_U]='\0';
		return &d;
	}
	return NULL_U;
}

void dirwalk_u(const char *dir, void (*fcn)(const char *))
{
	DIR_U *dfd;
	Dirent_U *dp;
	char name[NAME_MAX];
	if((dfd=opendir_u(dir))==NULL_U)
	{
		fprintf(stderr,"dirwalk:can't open %s\n",dir);
		return;
	}
	while((dp=readdir_u(dfd))!=NULL_U)
	{
		if(strcmp_p(dp->name,".")==0
		||strcmp_p(dp->name,"..")==0)
			continue;
		if(strlen_p(dp->name)+strlen_p(dir)+2>sizeof(name))
			fprintf(stderr,
				"dirwalk: name %s/%s too long\n",dir,dp->name);
		else
		{
			sprintf(name,"%s/%s",dir,dp->name);
			(*fcn)(name);
		};
	}
	closedir_u(dfd);
}
void fsize_u(const char *name)
{
	struct stat stbuf;
	if(stat(name,&stbuf)==-1)
	{
		fprintf(stderr,"fsize: can't access %s\n",name);
		return;
	}
	if((stbuf.st_mode&S_IFMT)==S_IFDIR)
		dirwalk_u(name,fsize_u);
	printf("%5lu %6o %3lu %8ld %s\n",stbuf.st_ino,stbuf.st_mode,
		stbuf.st_nlink,stbuf.st_size,name);
}
#define MAXBYTES (unsigned)10240
static unsigned maxalloc;
static Header_u base;/*空链表开始*/
static Header_u *freep=NULL_U;
#define NALLOC_U 1024
static Header_u*morecore_u(unsigned nu)
{
	Header_u *hp;
	void free_u(void*);
	char *cp;
	if(nu<NALLOC_U)
		nu=NALLOC_U;
	cp=sbrk(nu*sizeof(Header_u));
	if(cp==(char*)-1)
		return NULL_U;
	hp=(Header_u*)cp;
	hp->s.size = nu;
    if (nu > maxalloc)
        maxalloc = nu;
    free_u((void *)(hp + 1));
    return freep;
}
void*malloc_u(unsigned nbytes)
{
	if(nbytes>MAXBYTES)
	{
		fprintf(stderr,"alloc:can't allocate more than %u bytes\n",nbytes);
		return NULL_U;
	}
	unsigned nunits;
	Header_u*p,*prevp;
	nunits=(nbytes+sizeof(Header_u)-1)/sizeof(Header_u)+1;
	if((prevp=freep)==NULL_U)
	{
		base.s.ptr=freep=prevp=&base;
		base.s.size=0;
	}
	for(p=prevp->s.ptr;;prevp=p,p=p->s.ptr)
	{
		if(p->s.size>=nunits)
		{

			if(p->s.size==nunits)
				prevp->s.ptr=p->s.ptr;
			else
			{
				p->s.size-=nunits;
				p+=p->s.size;
				p->s.size=nunits;
			};
			freep=prevp;
			return (void*)(p+1);
		}
		if((p=freep)) 
			if((p=morecore_u(nunits))==NULL_U)
				return NULL_U;
	}
}
void free_u(void*ap)
{
	Header_u*hp,*p;
	hp=(Header_u*)ap-1;
	if(hp->s.size==0||hp->s.size>maxalloc)
	{
		fprintf(stderr,"free:can't free %u units\n",hp->s.size);
		return;
	}
	for(p=freep;!(hp>p&&hp<p->s.ptr);p=p->s.ptr)
		if(p->s.ptr<=p&&(hp<p->s.ptr||hp>p))
			break;
	if(hp+hp->s.size==p->s.ptr)
	{
		hp->s.size+=p->s.ptr->s.size;
		hp->s.ptr=p->s.ptr->s.ptr;
	}else
		hp->s.ptr=p->s.ptr;
	if(p+p->s.size==hp)
	{
		p->s.size+=hp->s.size;
		p->s.ptr=hp->s.ptr;
	}else
		p->s.ptr=hp;
	freep=p;
}


void *calloc_u(unsigned n,unsigned size)
{
	char *p,*q;
	unsigned nc=n*size;
	if((p=q=malloc_u(nc))!=NULL_U)
		while(nc-->0)*p++='\0';
	return q;
}


unsigned bfree(char *p,unsigned n)
{
	Header_u *hp;
	if(n<sizeof(Header_u))
		return 0;
	hp=(Header_u*)p;
	hp->s.size=n/sizeof(Header_u);
	free_u((void*)(hp+1));
	return hp->s.size;
}