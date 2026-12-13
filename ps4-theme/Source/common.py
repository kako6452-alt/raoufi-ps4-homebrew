import subprocess, numpy as np, cv2, os, tempfile
from PIL import Image
W,H=1920,1080
PAL=dict(bg0=(7,11,26),bg1=(14,24,56),blue=(47,123,255),cyan=(62,230,255),
         violet=(138,92,255),pink=(255,95,168),mint=(92,242,196),indigo=(70,60,200))
def svg2rgba(svg,w,h):
    with tempfile.NamedTemporaryFile('w',suffix='.svg',delete=False) as f: f.write(svg); p=f.name
    o=p+'.png'; subprocess.run(['rsvg-convert','-w',str(w),'-h',str(h),'-o',o,p],check=True)
    a=np.array(Image.open(o).convert('RGBA')).astype(np.float32)/255; os.remove(p);os.remove(o); return a
def blur(img,s):
    # wide blur at quarter size
    h,w=img.shape[:2]; f=4 if s>12 else 1
    sm=cv2.resize(img,(w//f,h//f),interpolation=cv2.INTER_AREA) if f>1 else img
    sm=cv2.GaussianBlur(sm,(0,0),s/f)
    return cv2.resize(sm,(w,h),interpolation=cv2.INTER_LINEAR) if f>1 else sm
def to8(img,noise=1.1,seed=1):
    rng=np.random.default_rng(seed)
    x=img*255+rng.normal(0,noise,img.shape).astype(np.float32)
    return np.clip(x+0.5,0,255).astype(np.uint8)
def glass(bg,m,tint=0.07,frost=28,refract=38,shadow=0.38,rim=None,sheen=0.16,light=(0,-1)):
    """bg HxWx3 float, m HxW float mask 0..1"""
    h,w=m.shape
    # drop shadow
    clean=bg
    sh=blur(np.roll(m,26,axis=0),30)
    bg=bg*(1-shadow*sh[...,None]*(1-m[...,None]))
    # refraction: displace frosted bg along mask gradient (lens edge)
    mb=cv2.GaussianBlur(m,(0,0),22)
    gx=cv2.Sobel(mb,cv2.CV_32F,1,0,ksize=5); gy=cv2.Sobel(mb,cv2.CV_32F,0,1,ksize=5)
    mag=np.sqrt(gx*gx+gy*gy)+1e-6; k=refract/ (mag.max())
    X,Y=np.meshgrid(np.arange(w,dtype=np.float32),np.arange(h,dtype=np.float32))
    fr0=blur(clean,frost)
    # chromatic dispersion: each channel bends a different amount
    chans=[]
    for c,ks in zip(range(3),(1.25,1.0,0.75)):
        chans.append(cv2.remap(np.ascontiguousarray(fr0[...,c]),X+gx*k*ks,Y+gy*k*ks,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REFLECT))
    fr=np.stack(chans,-1)
    # vibrancy: saturate + lift what is seen through the glass
    g=fr.mean(-1,keepdims=True); fr=g+(fr-g)*1.25
    fr=fr*1.12+tint
    # vertical sheen inside glass
    ys,xs=np.nonzero(m>0.5)
    if len(ys):
        y0,y1=ys.min(),ys.max(); t=np.clip((Y-y0)/max(1,(y1-y0)),0,1)
        fr=fr+(sheen*(1-t)**2)[...,None]
    # inner edge glow
    er=cv2.erode(m,np.ones((9,9),np.uint8)); edge=blur(np.clip(m-er,0,1),3)
    fr=fr+0.35*edge[...,None]
    out=bg*(1-m[...,None])+fr*m[...,None]
    if rim is not None:  # rgba rim highlight layer
        out=out*(1-rim[...,3:])+rim[...,:3]*rim[...,3:]
    return np.clip(out,0,1)
def save(a8,path):
    os.makedirs(os.path.dirname(path),exist_ok=True)
    Image.fromarray(a8).save(path)
def auto_rim(m,width=3,light=(-0.6,-0.8),strength=0.9):
    er=cv2.erode(m,np.ones((width*2+1,width*2+1),np.uint8))
    edge=cv2.GaussianBlur(np.clip(m-er,0,1),(0,0),0.8)
    mb=cv2.GaussianBlur(m,(0,0),4)
    gx=cv2.Sobel(mb,cv2.CV_32F,1,0,ksize=3); gy=cv2.Sobel(mb,cv2.CV_32F,0,1,ksize=3)
    mag=np.sqrt(gx*gx+gy*gy)+1e-6; nx,ny=-gx/mag,-gy/mag   # outward normal
    d=nx*light[0]+ny*light[1]
    inten=edge*(0.18+0.82*np.clip(d,0,1)+0.45*np.clip(-d,0,1))*strength
    rim=np.zeros(m.shape+(4,),np.float32); rim[...,:3]=1; rim[...,3]=np.clip(inten,0,1)
    return rim
def compose_glass(bg,m,**kw):
    return glass(bg,m,rim=auto_rim(m),**kw)
