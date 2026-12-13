import numpy as np, sys, os
from scipy.io import wavfile
from scipy.signal import fftconvolve, butter, sosfilt
SR=48000; out=sys.argv[1]; os.makedirs(out,exist_ok=True)
def bell(f,dur,amp=1.0,decay=1.0):
    t=np.arange(int(dur*SR))/SR
    parts=[(1,1,1),(2.76,.45,1.8),(5.40,.22,2.8),(8.93,.10,4.0)]
    y=sum(a*np.sin(2*np.pi*f*r*t)*np.exp(-t*(6/decay)*d) for r,a,d in parts)
    att=np.clip(t/0.002,0,1); return amp*y*att
def place(buf,sig,at):
    i=int(at*SR); n=min(len(sig),len(buf)-i); buf[i:i+n]+=sig[:n]
def room(y,length=0.6,mix=0.18,seed=3):
    rng=np.random.default_rng(seed); n=int(length*SR)
    ir=rng.normal(0,1,n)*np.exp(-np.arange(n)/SR*7/length); ir/=np.sqrt((ir**2).sum())
    return y*(1-mix)+fftconvolve(y,ir)[:len(y)]*mix
def norm(y,db):
    return y/np.abs(y).max()*10**(db/20)
def w16(name,y):
    wavfile.write(f'{out}/{name}.wav',SR,(np.clip(y,-1,1)*32767).astype(np.int16)); print(name,len(y)/SR,'s')
# --- effects (mono) ---
b=np.zeros(int(0.12*SR)); place(b,bell(1760,0.12,decay=0.25),0)
place(b,bell(3520,0.06,0.25,0.12),0); w16('se_cursor',norm(room(b,0.25,0.12),-10))
b=np.zeros(int(0.5*SR)); place(b,bell(1318.5,0.45,decay=0.9),0); place(b,bell(1975.5,0.42,0.9,decay=1.0),0.055)
w16('se_decide',norm(room(b,0.5),-6))
b=np.zeros(int(0.38*SR)); place(b,bell(987.8,0.3,0.8,0.7),0); place(b,bell(659.3,0.32,0.75,0.8),0.06)
sos=butter(2,3500,'low',fs=SR,output='sos'); w16('se_cancel',norm(room(sosfilt(sos,b),0.4),-8))
# --- home BGM: 64 s seamless ambient loop (stereo) ---
L=64.0; TAIL=6.0; N=int((L+TAIL)*SR); t=np.arange(N)/SR
def hz(n): return 440*2**((n-69)/12)
chords=[[50,54,57,61,64],[47,50,54,57,61],[43,47,50,54,61],[45,50,52,54,59]]  # Dmaj9 Bm9 Gmaj7#11 A6sus
st=np.zeros((N,2))
seg=8.0
for k in range(8):
    c=chords[k%4]; t0=k*seg
    env=np.clip((t-t0)/2.5,0,1)*np.clip((t0+seg+3-t)/3,0,1)
    env=np.where((t>=t0)&(t<=t0+seg+3),env,0)
    for j,n in enumerate(c):
        f=hz(n)
        for ch,det in ((0,-0.12),(1,0.12)):
            ph=2*np.pi*(f+det*(j+1))*t
            lfo=1+0.15*np.sin(2*np.pi*(0.07+0.013*j)*t+j)
            st[:,ch]+=env*lfo*(np.sin(ph)+0.3*np.sin(2*ph)+0.08*np.sin(3*ph))*0.07
# glass sparkles: arpeggio from current chord, 2 octaves up, gentle, panned
rng=np.random.default_rng(7)
for beat in np.arange(0,L,1.0):
    if rng.random()<0.55:
        c=chords[int(beat//seg)%4]; n=c[rng.integers(len(c))]+24
        s=bell(hz(n),2.5,0.09,decay=3.5); p=rng.uniform(0.2,0.8)
        i=int((beat+rng.choice([0,0.5]))*SR); m=min(len(s),N-i)
        st[i:i+m,0]+=s[:m]*(1-p); st[i:i+m,1]+=s[:m]*p
sos=butter(2,6000,'low',fs=SR,output='sos'); st=sosfilt(sos,st,axis=0)
# reverb
ir=rng.normal(0,1,(int(3*SR),2))*np.exp(-np.arange(int(3*SR))/SR*2.2)[:,None]; ir/=np.sqrt((ir**2).sum(0))
wet=np.stack([fftconvolve(st[:,c],ir[:,c])[:N] for c in (0,1)],1)
mix=st*0.7+wet*0.45
loop=mix[:int(L*SR)].copy(); loop[:int(TAIL*SR)]+=mix[int(L*SR):]   # wrap tail -> seamless loop
loop=norm(loop,-4)
wavfile.write(f'{out}/bgm_home.wav',SR,(loop*32767).astype(np.int16)); print('bgm_home',L,'s stereo')
