from common import *
from icons import squircle,DEFS,FUNC,CONTENT
from PIL import Image,ImageDraw,ImageFont,ImageFilter
import sys
OUT=sys.argv[1]; PREV=sys.argv[2]; os.makedirs(PREV,exist_ok=True)
T=OUT+'/texture'
FD='/usr/share/fonts/opentype/inter/InterDisplay-'; FI='/usr/share/fonts/opentype/inter/Inter-'
def font(w,s,disp=True):
    p=(FD if disp else FI)+w+'.otf'
    return ImageFont.truetype(p,s)
home=Image.open(T+'/background/homescreen.png').convert('RGBA')
func=Image.open(T+'/background/functionscreen.png').convert('RGBA')
LABEL={'community':'Communities','event':'Events','friend':'Friends','message':'Messages','notification':'Notifications',
'party':'Party','power':'Power','setting':'Settings','trophy':'Trophies'}
FOCUS=(77,163,255)
def rr_mask(w,h,r): 
    m=Image.new('L',(w,h),0); ImageDraw.Draw(m).rounded_rectangle((0,0,w-1,h-1),r,fill=255); return m
def glass_panel(img,box,r,alpha=46,blur_r=24):
    x0,y0,x1,y1=box; w,h=x1-x0,y1-y0
    crop=img.crop(box).filter(ImageFilter.GaussianBlur(blur_r))
    tint=Image.new('RGBA',(w,h),(255,255,255,alpha)); crop=Image.alpha_composite(crop,tint)
    m=rr_mask(w,h,r); img.paste(crop,(x0,y0),m)
    d=ImageDraw.Draw(img); d.rounded_rectangle(box,r,outline=(255,255,255,110),width=2)
def game_tile(sz,c1,c2,title):
    t=Image.new('RGBA',(sz,sz)); d=ImageDraw.Draw(t)
    for y in range(sz):
        k=y/sz; d.line([(0,y),(sz,y)],fill=tuple(int(a*(1-k)+b*k) for a,b in zip(c1,c2))+(255,))
    d.ellipse((sz*.45,-sz*.2,sz*1.3,sz*.6),fill=(255,255,255,40))
    d.text((sz*.08,sz*.78),title,font=font('SemiBold',int(sz*.09)),fill=(255,255,255,235))
    m=rr_mask(sz,sz,int(sz*.12)); out=Image.new('RGBA',(sz,sz)); out.paste(t,(0,0),m); return out
def home_mock():
    im=home.copy(); d=ImageDraw.Draw(im)
    # system homescreen-dimmer over function area (#2EFFFFFF approximated)
    band=Image.new('RGBA',(1920,230),(255,255,255,38)); im.alpha_composite(band,(0,0))
    d.line([(0,230),(1920,230)],fill=(255,255,255,70),width=1)
    xs=1920/2-4*150
    for i,n in enumerate(['notification','friend','message','party','community','event','trophy','setting','power']):
        ic=Image.open(f'{T}/function_icon/{n}.png').resize((88,88),Image.LANCZOS); im.alpha_composite(ic,(int(xs+i*150-44),70))
    d.text((1780,40),'3:17',font=font('SemiBold',34),fill='white',anchor='ra')
    d.ellipse((1800,26,1856,82),fill=(120,170,255,255)); d.text((1828,54),'AB',font=font('Bold',22),fill='white',anchor='mm')
    # content row
    x=120; y=330; sel=360
    tiles=[('sel',None)]+[(n,None) for n in ['library','tv_video','browser','capture_gallery','music']]+[('g1',None),('folder',None)]
    big=game_tile(sel,(255,120,180),(90,60,220),'Your Game')
    sh=Image.new('RGBA',(sel+80,sel+80)); ImageDraw.Draw(sh).rounded_rectangle((40,52,sel+40,sel+52),44,fill=(5,10,30,150)); sh=sh.filter(ImageFilter.GaussianBlur(18))
    im.alpha_composite(sh,(x-40,y-40)); im.alpha_composite(big,(x,y))
    d.rounded_rectangle((x-7,y-7,x+sel+6,y+sel+6),50,outline=FOCUS+(255,),width=6)
    d.text((x,y+sel+26),'Your Game',font=font('SemiBold',40),fill='white')
    glass_panel(im,(x,y+sel+90,x+260,y+sel+150),30,alpha=40); d.text((x+130,y+sel+120),'Start',font=font('SemiBold',30),fill='white',anchor='mm')
    xx=x+sel+40
    for n,_ in tiles[1:]:
        if n=='g1': ic=game_tile(220,(80,220,200),(30,80,200),'Game 2')
        else: ic=Image.open(f'{T}/content_icon/{n}.png').resize((220,220),Image.LANCZOS)
        im.alpha_composite(ic,(xx,y)); xx+=244
    return im
def func_mock(selected='trophy'):
    im=func.copy(); d=ImageDraw.Draw(im)
    im.alpha_composite(Image.new('RGBA',(1920,1080),(255,255,255,20)))  # functionscreen-dimmer #14FFFFFF
    order=['notification','friend','community','event','message','party','trophy','setting','power']
    xs=1920/2-4*175
    for i,n in enumerate(order):
        cx=int(xs+i*175)
        if n==selected:
            ic=Image.open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'extra_glow_icons',f'{n}_glow.png')).resize((190,190),Image.LANCZOS); im.alpha_composite(ic,(cx-95,420))
            d.text((cx,640),LABEL[n],font=font('SemiBold',30),fill='white',anchor='mm')
        else:
            ic=Image.open(f'{T}/function_icon/{n}.png').resize((128,128),Image.LANCZOS); im.alpha_composite(ic,(cx-64,451))
    return im
hm=home_mock(); hm.convert('RGB').save(PREV+'/01_home_screen.png')
fm=func_mock(); fm.convert('RGB').save(PREV+'/02_function_screen.png')
# texture/preview.png 1920x1080 (shown before applying)
hm.convert('RGB').save(T+'/preview.png')  # 1920x1080 per consolemods wiki
# sce_sys/pic1.png 1920x1080 store/info art
p=home.copy(); d=ImageDraw.Draw(p)
glass_panel(p,(560,330,1360,750),70,alpha=34,blur_r=30)
d.text((960,470),'Liquid Glass',font=font('Bold',112),fill='white',anchor='mm')
d.text((960,580),'A complete glass interface for PS4',font=font('Medium',40),fill=(235,240,255),anchor='mm')
d.text((960,670),'Developed by Afghanistan Boy',font=font('Medium',28),fill=(210,220,255),anchor='mm')
p.convert('RGB').save(OUT+'/sce_sys/pic1.png') if os.path.isdir(OUT+'/sce_sys') else (os.makedirs(OUT+'/sce_sys'),p.convert('RGB').save(OUT+'/sce_sys/pic1.png'))
# sce_sys/icon0.png 512x512: glass squircle over the wallpaper, liquid-drop mark
bgc=home.crop((1180,560,1700,1080)).resize((512,512),Image.LANCZOS)
sq=squircle(256,256,252)
svg=f'''<svg xmlns="http://www.w3.org/2000/svg" width="512" height="512" viewBox="0 0 512 512"><defs>{DEFS.format(d=8,sd=10,b=30)}
<clipPath id="c"><path d="{sq}"/></clipPath><radialGradient id="dr" cx=".35" cy=".3" r=".9"><stop offset="0" stop-color="#fff" stop-opacity=".95"/><stop offset=".55" stop-color="#CFE3FF" stop-opacity=".55"/><stop offset="1" stop-color="#8FB4FF" stop-opacity=".35"/></radialGradient></defs>
<g clip-path="url(#c)"><rect width="512" height="512" fill="#fff" opacity=".10"/><ellipse cx="256" cy="40" rx="300" ry="170" fill="url(#sheen)"/></g>
<g filter="url(#gs)"><path d="M256 92 C 300 160, 370 230, 370 300 A 114 114 0 0 1 142 300 C 142 230, 212 160, 256 92Z" fill="url(#dr)"/>
<path d="M256 92 C 300 160, 370 230, 370 300 A 114 114 0 0 1 142 300 C 142 230, 212 160, 256 92Z" fill="none" stroke="url(#rim)" stroke-width="5"/>
<ellipse cx="214" cy="292" rx="22" ry="40" fill="#fff" opacity=".65" transform="rotate(20 214 292)"/></g>
<path d="{sq}" fill="none" stroke="url(#rim)" stroke-width="7"/></svg>'''
a=svg2rgba(svg,512,512); top=Image.fromarray((a*255+.5).astype(np.uint8))
m=Image.fromarray((svg2rgba(f'<svg xmlns="http://www.w3.org/2000/svg" width="512" height="512"><path d="{sq}" fill="#fff"/></svg>',512,512)[...,3]*255).astype(np.uint8))
base=Image.new('RGBA',(512,512),(0,0,0,0)); base.paste(bgc.filter(ImageFilter.GaussianBlur(6)),(0,0),m); base.alpha_composite(top)
base.save(OUT+'/sce_sys/icon0.png')
print('screens ok')

# design system sheet
ds=Image.new('RGBA',(1920,1080),(9,13,30,255)); ds.alpha_composite(home.filter(ImageFilter.GaussianBlur(40)).point(lambda v:int(v*.55)))
d=ImageDraw.Draw(ds)
d.text((90,70),'Liquid Glass for PS4 - design system',font=font('Bold',58),fill='white')
d.text((90,145),'One material, one light source (top-left), one palette, one type family.',font=font('Medium',30),fill=(200,212,240))
sw=[('Midnight','#070B1A'),('Deep Indigo','#0E1838'),('Glass Blue','#2F7BFF'),('Ice Cyan','#3EE6FF'),('Violet','#8A5CFF'),('Orchid','#FF5FA8'),('Mint','#5CF2C4'),('Focus','#4DA3FF')]
for i,(n,h) in enumerate(sw):
    x=90+i*220; d.rounded_rectangle((x,230,x+190,350),28,fill=h,outline=(255,255,255,90),width=2)
    d.text((x,365),n,font=font('SemiBold',26),fill='white'); d.text((x,398),h,font=font('Regular',22,False),fill=(190,200,230))
glass_panel(ds,(90,470,900,1000),48,alpha=30,blur_r=20)
d.text((130,500),'Glass recipe',font=font('Bold',38),fill='white')
for j,t in enumerate(['Frost: wide blur of what is behind','Refraction: edges bend the scene, RGB split','Vibrancy: +25% saturation through glass','Rim light: bright top-left, soft bottom-right','Sheen: white fade over the top third','Shadow: soft, 26px drop, navy not black','Corners: continuous squircle (n=5)']):
    d.text((130,565+j*58),'-  '+t,font=font('Medium',28,False),fill=(225,232,250))
glass_panel(ds,(960,470,1830,1000),48,alpha=30,blur_r=20)
d.text((1000,500),'Type - Inter Display (artwork only)',font=font('Bold',38),fill='white')
d.text((1000,570),'Liquid Glass',font=font('Bold',72),fill='white'); d.text((1000,665),'Title  SemiBold 40',font=font('SemiBold',40),fill='white')
d.text((1000,725),'Body  Medium 28',font=font('Medium',28),fill=(220,228,250))
for k,n in enumerate(FUNC):
    ic=Image.open(f'{T}/function_icon/{n}.png').resize((80,80),Image.LANCZOS); ds.alpha_composite(ic,(1000+k*90,800))
for k,n in enumerate(CONTENT):
    ic=Image.open(f'{T}/content_icon/{n}.png').resize((80,80),Image.LANCZOS); ds.alpha_composite(ic,(1000+k*90,895))
ds.convert('RGB').save(PREV+'/03_design_system.png')
