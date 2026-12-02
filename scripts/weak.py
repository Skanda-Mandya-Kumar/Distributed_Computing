import csv,sys,statistics
g={}
for r in csv.DictReader(sys.stdin):
 key=tuple(r[x] for x in ['mode','m','n','k','ranks','threads','tile']);g.setdefault(key,[]).append(float(r['total_s']))
for key,v in g.items():
 mode,m,n,k,p,t,tile=key
 base=next((statistics.median(w) for q,w in g.items() if q==(mode,str(int(m)//int(p)),n,k,'1',t,tile)),None) if int(m)%int(p)==0 else None
 print(key,'weak_efficiency',base/statistics.median(v) if base else 'N/A')
