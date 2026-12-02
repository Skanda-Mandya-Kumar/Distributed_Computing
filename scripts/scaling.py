import csv,sys,statistics
groups={}
for r in csv.DictReader(sys.stdin):
 key=tuple(r[x] for x in ['mode','m','n','k','ranks','threads','tile']);groups.setdefault(key,[]).append(float(r['total_s']))
med={k:statistics.median(v) for k,v in groups.items()}
for k,t in med.items():
 mode,m,n,kdim,p,th,tile=k
 baseline=next((v for q,v in med.items() if q[0]=='serial' and q[1:4]==(m,n,kdim)),None)
 print(k,'median_s',t,'speedup',baseline/t if baseline else 'N/A','efficiency',baseline/t/(int(p)*int(th)) if baseline else 'N/A')
