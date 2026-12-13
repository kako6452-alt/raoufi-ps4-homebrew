from common import *
def base():
    Y,X=np.mgrid[0:H,0:W].astype(np.float32)
    t=np.clip(Y/H*0.75+X/W*0.25,0,1)[...,None]
    c0=np.array(PAL['bg0'])/255; c1=np.array(PAL['bg1'])/255
    img=c0*(1-t)+c1*t
    # aurora blobs (screen blend), drawn at quarter size
    q=np.zeros((H//4,W//4,3),np.float32)
    blobs=[('blue',(300,820),(520,300),1.0),('violet',(1250,950),(600,260),0.85),
           ('cyan',(1700,260),(360,280),0.65),('pink',(1550,780),(300,200),0.55),
           ('indigo',(700,180),(600,220),0.55),('mint',(80,420),(220,180),0.25),
           ('blue',(1000,600),(420,160),0.35)]
    for name,(cx,cy),(rx,ry),a in blobs:
        layer=np.zeros_like(q); col=np.array(PAL[name])/255*a
        cv2.ellipse(layer,(cx//4,cy//4),(rx//4,ry//4),0,0,360,col.tolist(),-1)
        layer=cv2.GaussianBlur(layer,(0,0),45)
        q=1-(1-q)*(1-layer)
    q=cv2.resize(q,(W,H),interpolation=cv2.INTER_CUBIC)
    img=1-(1-img)*(1-q)
    # vignette
    v=((X-W/2)/(W*0.75))**2+((Y-H/2)/(H*0.8))**2
    img=img*(1-0.35*np.clip(v,0,1))[...,None]
    return img.astype(np.float32)
SHAPES='''<svg xmlns="http://www.w3.org/2000/svg" width="1920" height="1080" viewBox="0 0 1920 1080">
<g fill="none" stroke="#fff" stroke-linecap="round">{s}</g><g fill="#fff">{f}</g></svg>'''
def mask(stroke='',fill=''):
    return svg2rgba(SHAPES.format(s=stroke,f=fill),W,H)[...,3]
def meta(balls):
    Y,X=np.mgrid[0:H,0:W].astype(np.float32); f=np.zeros((H,W),np.float32)
    for cx,cy,r in balls: f+=r*r/((X-cx)**2+(Y-cy)**2+1)
    return np.clip((f-1.0)/0.06+0.5,0,1)
def home():
    img=base()
    layers=[
      mask(fill='<circle cx="250" cy="170" r="290"/>'),
      mask(stroke='<path d="M-120 960 C 300 760, 700 1080, 1120 900 S 1700 720, 2060 850" stroke-width="150"/>'),
      mask(stroke='<path d="M-100 1050 C 500 900, 900 1110, 1400 990 S 1880 900, 2060 965" stroke-width="64"/>'),
      mask(fill='<rect x="1420" y="110" width="400" height="128" rx="64" transform="rotate(-10 1620 174)"/>'),
      meta([(1640,470,58),(1735,520,40),(1580,545,26)]),
      mask(fill='<circle cx="180" cy="620" r="34"/>'),
    ]
    for i,m in enumerate(layers):
        img=compose_glass(img,m,tint=0.05 if i!=1 else 0.04,frost=30,refract=46 if i in(0,3) else 30)
    return img
if __name__=='__main__':
    import sys
    out=sys.argv[1]
    hm=home(); np.save('/tmp/home.npy',hm)
    save(to8(hm),out+'/texture/background/homescreen.png')
    # function screen: same world, heavily frosted (Control Centre feel)
    fs=blur(hm,60)*0.82+0.06
    Y,X=np.mgrid[0:H,0:W].astype(np.float32)
    fs=fs+(0.06*np.clip(1-Y/H,0,1)**2)[...,None]
    save(to8(np.clip(fs,0,1),seed=2),out+'/texture/background/functionscreen.png')
    print('done')
