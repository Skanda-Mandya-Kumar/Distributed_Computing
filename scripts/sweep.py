import argparse,csv,subprocess,shlex
p=argparse.ArgumentParser();p.add_argument('shapes');p.add_argument('--exe',default='./build/gemm');p.add_argument('--launcher',default='mpirun');p.add_argument('--reps',type=int,default=3);a=p.parse_args()
print('mode,m,n,k,ranks,threads,tile,total_s,compute_s,comm_s,gflops,error',flush=True)
with open(a.shapes) as f:
 for r in csv.DictReader(f):
  cmd=shlex.split(a.launcher)+['-np',r['ranks'],a.exe]+[r[x] for x in ['mode','m','n','k','threads','tile']]
  for _ in range(a.reps): print(subprocess.check_output(cmd,text=True).strip(),flush=True)
