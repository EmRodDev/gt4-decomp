/* compiler: ee-gcc2.96-nsa-nogcse */
extern "C" int func_00476768(void *,void *);
extern "C" void func_004768C0(void *);
struct Val { int kind; float value; char pad[8];
 Val() {kind=1;}
 Val(const Val &v) {func_00476768(this,(void *)&v);}
 ~Val() {func_004768C0(this);}
};
struct Args { int a,b; char *end; };
struct Cell { char pad[0x14]; int key; };
struct Car { char pad[0x3460]; int flag; };
struct Lst { int count; int x; Car **items; };
struct Src { char pad[0x60]; Lst *l; char pad2[0xC]; void *adj; };
struct Node { Node *next; int a,b; Cell *c; };
struct Obj { char pad[4]; int f4; char pad2[0x40]; int f48; char pad3[0x4AC]; Src *src; char pad4[0x64]; Node *head; };
extern char D_006A4540[],D_006A4550[],D_006A4560[],D_006A4578[],D_006A4588[];
extern "C" {
void func_003DFA98(void *,int) throw();
void func_003DFBC8(void *,int,void *) throw();
void func_003DFC28(void *,int,int) throw();
void func_003E0158(void *,int,int,int,int,...) throw();
int func_003E0718(void *,void *);
void func_0040C4C0(void *,void *) throw();
void func_0040C538(void *,void *,int) throw();
int func_00447598(void *,int);
void func_00476AE8(void *,void *); void func_00476B30(void *,int);
char *func_004772A8(void *);
void func_00480FA0(void *,int);
unsigned func_0057F260(const char *) throw();
int func_005FBDD0(void *,const char *,unsigned,unsigned);
}
Val func_003DF7C8(void *,void *,int,Args *) throw();
static inline void *entry(Obj *o,int i) { return (char *)o+i*0xc0+0x8c; }
extern "C" Val func_0040C638(Obj *self,void *name,int n,Args *args) {
 if(func_005FBDD0(name,D_006A4540,0,func_0057F260(D_006A4540))==0) {
  char *s=func_004772A8(args->end-8);
  int len=func_0057F260(s);
  int idx=s[len-1]-'1';
  func_00480FA0(args,n);
  Val t; func_00476AE8(&t,entry(self,idx)); return t;
 } else if(func_005FBDD0(name,D_006A4550,0,func_0057F260(D_006A4550))==0) {
  self->f48=1;
  func_0040C538(self,self->src,0);
  int found=0,i=0;
  for(Node *p=self->head;p;p=p->next,i++) {
   func_003DFBC8(self,i,p->c);
   func_003DFC28(self,i,p->c->key);
   func_003E0158(self,i,p->b-p->a,0,1,p->a);
   func_003E0158(self,i,p->b,0,0,-1);
   if(p->c->key==self->f4) found=i;
  }
  func_003DFA98(self,found);
 } else if(func_005FBDD0(name,D_006A4560,0,func_0057F260(D_006A4560))==0) {
  func_0040C538(self,self->src,1);
  int found=0,i=0;
  for(Node *p=self->head;p;p=p->next,i++) {
   func_003DFBC8(self,i,p->c);
   func_003DFC28(self,i,p->c->key);
   func_003E0158(self,i,p->b,0,1,-1);
   if(p->c->key==self->f4) found=i;
  }
  func_003DFA98(self,found);
 } else if(func_005FBDD0(name,D_006A4578,0,func_0057F260(D_006A4578))==0) {
  Src *s=self->src;
  int cnt=s->l->count;
  func_0040C4C0(self,s);
  s=self->src;
  void *adj=s->adj;
  for(int i=0;i<cnt;i++) func_003E0158(self,i,func_00447598(adj,i),1,0,-1);
  func_003DFA98(self,func_003E0718(self,self->src));
 } else if(func_005FBDD0(name,D_006A4588,0,func_0057F260(D_006A4588))==0) {
  int r=1;
  Src *s=self->src; int cnt=s->l->count;
  for(int i=0;i<cnt;i++) if(s->l->items[i]->flag) {r=0;break;}
  func_00480FA0(args,n);
  Val t; func_00476B30(&t,r); return t;
 } else {
  return func_003DF7C8(self,name,n,args);
 }
 func_00480FA0(args,n); return Val();
}
