# repair a colouring: find all monochromatic 6-sets (./chk), flip a small hitting set of their sums, repeat
import subprocess,random,sys,itertools,time
N=int(sys.argv[1]); seed=int(sys.argv[2]); random.seed(seed)
w=[random.choice('01') for _ in range(N)]
hist=[0]*(N+1); t0=time.time()
for it in range(60):
    open(f'c{N}_{seed}.txt','w').write(''.join(w))
    out=subprocess.run(['./chk','6',f'c{N}_{seed}.txt','1000000'],capture_output=True,text=True).stdout.split('\n')
    sets=[]
    for l in out:
        if l.startswith('MONO'):
            A=list(map(int,l.split(':')[1].split())); S={0}
            for a in A: S|={s+a for s in S}
            S.discard(0); sets.append(S)
    print(f'round {it} mono={len(sets)} t={time.time()-t0:.0f}',flush=True)
    if not sets: print('FOUND'); break
    while sets:
        cnt={}
        for S in sets:
            for x in S: cnt[x]=cnt.get(x,0)+1
        x=max(cnt,key=lambda x:(cnt[x]*(0.15+(x/N))**2)/(1+3*hist[x])+random.random()*1e-6)
        w[x-1]='1' if w[x-1]=='0' else '0'; hist[x]+=1
        sets=[S for S in sets if x not in S]
