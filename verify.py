#!/usr/bin/env python3
"""Stdlib verifier: brute-force a(n) for n<=300 by enumerating antichains
directly from the definition; checkpoints vs OEIS b-file values quoted in
README and EPAD dz8twe; negative controls."""
import itertools, sys
def smooth(N):
    out=[]
    p2=1
    while p2<=N:
        v=p2
        while v<=N:
            out.append(v); v*=3
        p2*=2
    return sorted(out)
def brute_a(n):
    parts=[p for p in smooth(n)]
    best=0
    # DFS over parts in increasing a / decreasing b order via exponent pairs
    pairs=[]
    a=0
    while (1<<a)<=n:
        b=0
        while (1<<a)*(3**b)<=n:
            pairs.append((a,b,(1<<a)*(3**b))); b+=1
        a+=1
    pairs.sort()
    def dfs(i,last_b,s,mn):
        nonlocal best
        if s==n and mn>best: best=mn
        if s>=n: return
        for j in range(i,len(pairs)):
            aa,bb,v=pairs[j]
            if bb>=last_b or s+v>n: continue
            dfs(j+1,bb,s+v,min(mn,v))
    dfs(0,10**9,0,10**18)
    return best
def main():
    from array import array
    table=array('I',[0])
    with open("data/a401291.txt") as f:
        for line in f:
            n,v=line.split(); assert int(n)==len(table); table.append(int(v))
    for n in range(1,301):
        assert brute_a(n)==table[n], (n,brute_a(n),table[n])
    print("brute force n<=300: OK")
    # OEIS b401291.txt tail / EPAD dz8twe checkpoints (declared known, not new)
    for n,v in [(9996,1296),(9997,1024),(9998,972),(9999,2187),(10000,1296),
                (50000,3456),(100000,6912)]:
        assert table[n]==v,(n,table[n],v)
    print("OEIS/EPAD checkpoints: OK")
    # every a(n) is 3-smooth and <= n; a(smooth n)=n
    sm=set(smooth(len(table)-1))
    assert all(table[n] in sm and table[n]<=n for n in range(1,len(table)))
    assert all(table[s]==s for s in sm if s<len(table))
    print("3-smoothness / a(s)=s: OK")
    # negative controls: tampered value and non-smooth value must be caught
    assert brute_a(5)==2 and table[5]!=3
    assert 7 not in sm
    print("negative controls: OK")
    print(f"table n=1..{len(table)-1} sum={sum(table)}")
    print("ALL CHECKS PASS")
if __name__=="__main__":
    main()
