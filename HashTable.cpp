namespace ARONA{
	#define X first
	#define Y second
	using ull=unsigned long long;
	const int SIZE=4e6+37;
	const int Null=-1;
	const int MAXLOOP=30;
	struct HashTable{
		pair<ull,int>a[SIZE+5],b[SIZE+5],c[SIZE+5];
		inline ull h1(const ull &x){
			return (x*0x9e3779b97f4a7c15)%SIZE;
		}
		inline ull h2(const ull &x){
			return (x*213)%SIZE;
		}
		inline ull h3(const ull &x){
			return ((x^(x<<23))*0x1919810ddd)%SIZE;
		}
		HashTable(){for(int i=0;i<=SIZE;i++)a[i].X=a[i].Y=b[i].X=b[i].Y=c[i].X=c[i].Y=Null;}
		inline void clear(){for(int i=0;i<=SIZE;i++)a[i].X=a[i].Y=b[i].X=b[i].Y=c[i].X=c[i].Y=Null;}
		inline ull find(const ull &x){
			if(a[h1(x)].X==x)return a[h1(x)].Y;
			if(b[h2(x)].X==x)return b[h2(x)].Y;
			if(c[h3(x)].X==x)return c[h3(x)].Y;
			return Null;
		}
		void erase(const ull &x){
			if(a[h1(x)].X==x){a[h1(x)]={-1,-1};return;}
			if(b[h2(x)].X==x){b[h2(x)]={-1,-1};return;}
			if(c[h3(x)].X==x){c[h3(x)]={-1,-1};return;}
		}
		void insert(const ull &key,const int &value){
			if(find(key)!=Null)return;
			pair<ull,int>now={key,value};
			if(a[h1(key)].X==Null){
				a[h1(key)]=now;
				return;
			}
			if(b[h2(key)].X==Null){
				b[h2(key)]=now;
				return;
			}
			if(c[h3(key)].X==Null){
				c[h3(key)]=now;
				return;
			}
			for(int i=1;;i++){
				if(a[h1(now.X)].X==Null){
					a[h1(now.X)]=now;
					return;
				}
				if(b[h2(now.X)].X==Null){
					b[h2(now.X)]=now;
					return;
				}
				if(c[h3(now.X)].X==Null){
					c[h3(now.X)]=now;
					return;
				}
				if(now.X==-1)return;
				if(i%3==0)swap(a[h1(now.X)],now);
				else if(i%3==1)swap(b[h2(now.X)],now);
				else swap(c[h3(now.X)],now);
			}
			assert(0);
		}
	};
}
using namespace ARONA;