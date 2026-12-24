from itertools import permutations, product
from collections import Counter, defaultdict
from math import comb, gcd, factorial
def asc(p): return sum(x<y for x,y in zip(p,p[1:]))
def E(n,j,a,b):
    p,q,c,s=min(a,b),n-1-max(a,b),max(0,a-b-1),max(0,b-a-1)
    def N(i):
        if i==0: return int((a,b)==(n-1,0))
        return sum((-1)**l*comb(i-1,l)*(i-l)**(p+q)*(i+1-l)**c*(i-1-l)**s for l in range(i))
    return sum((-1)**(j-i)*comb(n-1-i,j-i)*N(i) for i in range(j+1))
paperT={6:[6,0,6,12,24,48,66,0,66,84,96,84,66,0,66,48,24,12,6,0,6]}
R=[]
for n in range(2,9):
    K=Counter();T=Counter();D=Counter();H=Counter();EE=Counter();Fc=Counter()
    for p in permutations(range(n)):
        a=asc(p);EE[a,p[0],p[-1]]+=1;Fc[a,p[0]]+=1
        d=[(p[i+1]-p[i])%n for i in range(n-1)]
        m=[0]*n
        for x in d:m[x]+=1
        D[tuple(m[1:])]+=1
        w=(p[0]-p[-1])%n;m[w]+=1;H[tuple(m[1:])]+=1
        if n<=7:
            k=tuple(asc([(x+c)%n for x in p]) for c in range(n));K[k]+=1
            for i in range(n):
                assert k[i]-k[i-1]==((n-i)%n==p[0])-((n-i)%n==p[-1])
        T[n*a+p[0]-p[-1]]+=1
    R.append(len(D))
    assert all(E(n,j,a,b)==EE[j,a,b] for j in range(n) for a in range(n) for b in range(n) if a!=b)
    # recursion
    # T via one-endpoint numbers of order n-1
    F1=Counter()
    for p in permutations(range(n-1)): F1[asc(p),p[0]]+=1
    for m in range(0,n*n):
        j,l=divmod(m,n)
        assert T[m]==(n*F1[j,l-1] if l else 0)
        if l: assert T[m]==n*E(n,j,l,0)
    if n==6: assert [T[m] for m in range(5,26)]==paperT[6]
    if 3<=n<=7:
        # dihedral invariance and exact symmetry group
        for k,v in K.items(): assert K[k[::-1]]==v and K[k[1:]+k[:1]]==v
        G=sum(all(K.get(tuple(k[s[i]] for i in range(n)),0)==v for k,v in K.items()) for s in permutations(range(n)))
        print('n',n,'order of symmetry group of k:',G)
    if n<=7:
      for k in (product(range(n),repeat=n) if n<=6 else K):   # corollary with E and arcs
        v=k[0];S=set(k)
        dev=[i for i in range(n) if k[i]!=v]
        val=0
        if len(S)==2 and max(S)-min(S)==1 and dev==list(range(dev[0],dev[-1]+1)):
            s,e=dev[0],dev[-1]
            a,b=((n-s)%n,(n-e-1)%n) if max(S)!=v else ((n-e-1)%n,(n-s)%n)
            val=E(n,v,a,b)
        assert K.get(k,0)==val,(k,K.get(k,0),val)
    # D from D-hat
    for m in D:
        s=0
        for dl in range(n-1):
            q=list(m);q[dl]+=1;s+=q[dl]*H[tuple(q)]
        assert s==n*D[m]
    # two-value cyclic + path theorem
    for a in range(1,n):
        d=gcd(a,n);v=[0]*(n-1);v[a-1]=n;assert H[tuple(v)]==(n if d==1 else 0)
        if d<2: continue
        n1=n//d
        for b in range(1,n):
            if b==a: continue
            v=[0]*(n-1);v[a-1]=n-d;v[b-1]=d
            assert H[tuple(v)]==(n*n1 if gcd(d,n1)==1 and gcd(b%d,d)==1 and (b-a)%n1==0 else 0),(n,a,b)
            v=[0]*(n-1);v[a-1]=n-d;v[b-1]=d-1
            assert D[tuple(v)]==(n if gcd(b%d,d)==1 else 0)
    # balanced
    h=(n-1)//2
    if n>=5:
        C=Counter();
        for ep in product((-1,0,1),repeat=h):
            v=[0]*(n-1)
            for l in range(1,h+1):v[l-1]=1+ep[l-1];v[n-l-1]=1-ep[l-1]
            if n%2==0:v[n//2-1]=1
            if sum((i+1)*x for i,x in enumerate(v))%n: C[D[tuple(v)]]+=1
        print('balanced',n,sorted(C.items()))
    if n%2==0: print('all-ones',n,D[(1,)*(n-1)])
print('R',R)
