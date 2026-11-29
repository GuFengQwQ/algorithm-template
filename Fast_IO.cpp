namespace IO{
	const int sz=1<<22;
	char a[sz+5],b[sz+5],*p1=a,*p2=a,*t=b,p[105];
	inline char gc(){
		return p1==p2?(p2=(p1=a)+fread(a,1,sz,stdin),p1==p2?EOF:*p1++):*p1++;
	}
	template<class T> void gi(T& x){
		x=0; char c=gc();
		bool f=0;
		for(;c<'0'||c>'9';c=gc()) f^=c=='-';
		for(;c>='0'&&c<='9';c=gc())
			x=x*10+(c-'0');
		if(f) x=-x;
	}
	inline void gs(char *s){
		char c=gc();
		while(c==' '||c=='\n'||c=='\r') c=gc();
		while(c!=' '&&c!='\n'&&c!='\r') *s++=c,c=gc();
		*s='\0';
	}
	inline void flush(){fwrite(b,1,t-b,stdout),t=b; }
	inline void pc(char x){*t++=x; if(t-b==sz) flush(); }
	template<class T> void pi(T x,char c='\n'){
		if(x<0) pc('-'),x=-x;
		if(x==0) pc('0'); int t=0;
		for(;x;x/=10) p[++t]=x%10+'0';
		for(;t;--t) pc(p[t]); pc(c);
	}
	struct F{~F(){flush();}}f;
}
using IO::gi;
using IO::gs;
using IO::pi;