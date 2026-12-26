from common import *
import math
def squircle(cx,cy,r,n=5,steps=240):
    pts=[]
    for i in range(steps):
        t=2*math.pi*i/steps; c,s=math.cos(t),math.sin(t)
        x=cx+r*abs(c)**(2/n)*(1 if c>=0 else -1); y=cy+r*abs(s)**(2/n)*(1 if s>=0 else -1)
        pts.append(f'{x:.2f},{y:.2f}')
    return 'M'+' L'.join(pts)+'Z'
def gear(cx=50,cy=50,ro=34,ri=26,teeth=8):
    p=[]
    for i in range(teeth*4):
        a=2*math.pi*i/(teeth*4)-math.pi/2; r=ro if (i%4) in (1,2) else ri
        p.append(f'{cx+r*math.cos(a):.2f},{cy+r*math.sin(a):.2f}')
    return 'M'+' L'.join(p)+'Z'
S='stroke="url(#gw)" stroke-width="7" fill="none" stroke-linecap="round" stroke-linejoin="round"'
F='fill="url(#gw)"'
S4=S.replace('stroke-width="7"','stroke-width="4"')
G={ # 100x100 glyphs
 'notification':f'<path {S} d="M50 17c-13 0-22 10-22 23v15l-7 11h58l-7-11V40c0-13-9-23-22-23z"/><path {S} d="M42 74a8 8 0 0 0 16 0"/>',
 'friend':f'<circle {S} cx="40" cy="36" r="12"/><path {S} d="M17 80c0-15 10-24 23-24s23 9 23 24"/><circle {S} cx="68" cy="34" r="9" opacity=".75"/><path {S} d="M66 53c10 1 18 9 18 22" opacity=".75"/>',
 'community':f'<circle {S} cx="50" cy="34" r="11"/><path {S} d="M30 78c0-13 9-21 20-21s20 8 20 21"/><circle {S} cx="21" cy="44" r="7" opacity=".7"/><circle {S} cx="79" cy="44" r="7" opacity=".7"/><path {S} d="M9 76c0-9 5-15 12-16M91 76c0-9-5-15-12-16" opacity=".7"/>',
 'event':f'<rect {S} x="18" y="24" width="64" height="58" rx="13"/><path {S} d="M18 42h64M36 16v14M64 16v14"/><circle {F} cx="38" cy="58" r="4.5"/><circle {F} cx="54" cy="58" r="4.5"/><circle {F} cx="38" cy="71" r="4.5"/>',
 'message':f'<path {S} d="M24 22h52a12 12 0 0 1 12 12v26a12 12 0 0 1-12 12H46l-16 12v-12h-6a12 12 0 0 1-12-12V34a12 12 0 0 1 12-12z"/><circle {F} cx="36" cy="47" r="4.5"/><circle {F} cx="50" cy="47" r="4.5"/><circle {F} cx="64" cy="47" r="4.5"/>',
 'party':f'<path {S} d="M20 60v-8a30 30 0 0 1 60 0v8"/><rect {S} x="16" y="56" width="14" height="24" rx="7"/><rect {S} x="70" y="56" width="14" height="24" rx="7"/><path {S} d="M23 80c2 8 12 10 22 10"/>',
 'trophy':f'<path {S} d="M32 18h36v22a18 18 0 0 1-36 0z"/><path {S} d="M32 26H20c0 12 6 18 13 19M68 26h12c0 12-6 18-13 19M50 58v14M36 84h28M40 72h20v12H40z"/>',
 'setting':f'<path {S} d="{gear()}"/><circle {S} cx="50" cy="50" r="10"/>',
 'power':f'<path {S} d="M33 28a28 28 0 1 0 34 0"/><path {S} d="M50 14v34"/>',
 # content glyphs
 'browser':f'<circle {S} cx="50" cy="50" r="34"/><path fill="#fff" d="M50 50 L68 26 L57 57Z"/><path fill="#fff" d="M50 50 L32 74 L43 43Z" opacity=".55"/><path {S4} d="M50 20v6M50 74v6M20 50h6M74 50h6"/>',
 'capture_gallery':f'<rect {S} x="26" y="18" width="56" height="46" rx="10" opacity=".55"/><rect {S} x="16" y="32" width="58" height="50" rx="11"/><path {S} d="M22 74l15-15 11 10 9-8 12 13"/><circle {F} cx="58" cy="47" r="5"/>',
 'share_play':f'<circle {S} cx="38" cy="50" r="22"/><circle {S} cx="62" cy="50" r="22" opacity=".7"/><path fill="#fff" d="M45 41 L60 50 L45 59Z"/>',
 'tv_video':f'<rect {S} x="14" y="20" width="72" height="48" rx="11"/><path {S} d="M36 82h28M50 68v14"/><path fill="#fff" d="M43 33 L61 44 L43 55Z"/>',
 'library':f'<rect {S} x="18" y="18" width="27" height="27" rx="8"/><rect {S} x="55" y="18" width="27" height="27" rx="8"/><rect {S} x="18" y="55" width="27" height="27" rx="8"/><rect {S} x="55" y="55" width="27" height="27" rx="8" opacity=".6"/>',
 'live_from_ps':f'<circle {F} cx="50" cy="50" r="8"/><path {S} d="M36 36a20 20 0 0 0 0 28M64 36a20 20 0 0 1 0 28"/><path {S} d="M24 24a37 37 0 0 0 0 52M76 24a37 37 0 0 1 0 52" opacity=".65"/>',
 'music':f'<path {S} d="M40 70V26l38-8v44"/><path {S} d="M40 36l38-8"/><ellipse {F} cx="31" cy="72" rx="11" ry="9"/><ellipse {F} cx="69" cy="64" rx="11" ry="9"/>',
 'disc':f'<circle {S} cx="50" cy="50" r="34"/><circle {S} cx="50" cy="50" r="9"/><path {S4} d="M50 26a24 24 0 0 1 24 24" opacity=".6"/><path {S4} d="M26 50a24 24 0 0 0 24 24" opacity=".4"/>',
 'folder':f'<path {S} d="M14 30a8 8 0 0 1 8-8h18l8 9h30a8 8 0 0 1 8 8v35a8 8 0 0 1-8 8H22a8 8 0 0 1-8-8z"/><path {S} d="M14 42h72" opacity=".6"/>',
}
DEFS='''<linearGradient id="gw" gradientUnits="userSpaceOnUse" x1="0" y1="10" x2="0" y2="95"><stop offset="0" stop-color="#fff"/><stop offset="1" stop-color="#fff" stop-opacity=".82"/></linearGradient>
<linearGradient id="rim" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#fff" stop-opacity=".95"/><stop offset=".45" stop-color="#fff" stop-opacity=".12"/><stop offset="1" stop-color="#fff" stop-opacity=".55"/></linearGradient>
<linearGradient id="sheen" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#fff" stop-opacity=".42"/><stop offset="1" stop-color="#fff" stop-opacity="0"/></linearGradient>
<filter id="gs" x="-30%" y="-30%" width="160%" height="160%"><feDropShadow dx="0" dy="{d}" stdDeviation="{sd}" flood-color="#06102a" flood-opacity=".45"/></filter>
<filter id="soft" x="-50%" y="-50%" width="200%" height="200%"><feGaussianBlur stdDeviation="{b}"/></filter>'''
CONTENT_HUES={'browser':('#5FD3FF','#1F5BFF'),'capture_gallery':('#FF8AC8','#8A4BFF'),'share_play':('#6FF5D0','#1A9BD8'),
 'tv_video':('#7C6BFF','#24196E'),'library':('#58A6FF','#3A2FC0'),'live_from_ps':('#FF8A8A','#E0246A'),
 'music':('#FF7AB0','#B4219C'),'disc':('#A9B9E0','#34416E'),'folder':('#5FE4FF','#2C6DF0')}
def content_svg(name,size=512):
    top,bot=CONTENT_HUES[name]; sq=squircle(256,256,252)
    return f'''<svg xmlns="http://www.w3.org/2000/svg" width="512" height="512" viewBox="0 0 512 512"><defs>{DEFS.format(d=8,sd=10,b=40)}
<linearGradient id="bg" x1="0" y1="0" x2=".35" y2="1"><stop offset="0" stop-color="{top}"/><stop offset="1" stop-color="{bot}"/></linearGradient>
<clipPath id="c"><path d="{sq}"/></clipPath></defs>
<g clip-path="url(#c)"><rect width="512" height="512" fill="url(#bg)"/>
<circle cx="120" cy="90" r="150" fill="#fff" opacity=".22" filter="url(#soft)"/><circle cx="430" cy="450" r="170" fill="{top}" opacity=".55" filter="url(#soft)"/>
<circle cx="256" cy="256" r="150" fill="#fff" opacity=".10"/>
<circle cx="256" cy="256" r="150" fill="none" stroke="url(#rim)" stroke-width="3"/>
<ellipse cx="256" cy="40" rx="300" ry="170" fill="url(#sheen)"/></g>
<g filter="url(#gs)" transform="translate(91 91) scale(3.3)">{G[name]}</g>
<path d="{sq}" fill="none" stroke="url(#rim)" stroke-width="7" clip-path="url(#c)"/></svg>'''
def overlay_svg():
    # transparent disc badge for the disc-thumbnail overlay slot
    return f'''<svg xmlns="http://www.w3.org/2000/svg" width="512" height="512" viewBox="0 0 512 512"><defs>{DEFS.format(d=6,sd=8,b=20)}
<radialGradient id="gl" cx=".35" cy=".3" r=".9"><stop offset="0" stop-color="#fff" stop-opacity=".55"/><stop offset="1" stop-color="#9DB6FF" stop-opacity=".18"/></radialGradient></defs>
<g transform="translate(352 352)"><circle r="132" fill="#0B1535" opacity=".35" filter="url(#soft)"/><circle r="120" fill="url(#gl)"/><circle r="118" fill="none" stroke="url(#rim)" stroke-width="5"/>
<g filter="url(#gs)" transform="translate(-75 -75) scale(1.5)">{G['disc']}</g></g></svg>'''
def func_svg(name,glow=False):
    if glow: W_,off='152',12
    else: W_,off='128',0
    gl=('<circle cx="76" cy="76" r="66" fill="#6FC3FF" opacity=".9" filter="url(#halo)"/>' if glow else '')
    return f'''<svg xmlns="http://www.w3.org/2000/svg" width="{W_}" height="{W_}" viewBox="0 0 {W_} {W_}"><defs>{DEFS.format(d=2,sd=2.5,b=4)}
<filter id="halo" x="-40%" y="-40%" width="180%" height="180%"><feGaussianBlur stdDeviation="7"/></filter>
<radialGradient id="body" cx=".3" cy=".2" r="1"><stop offset="0" stop-color="#fff" stop-opacity="{'.48' if glow else '.30'}"/><stop offset=".6" stop-color="#C9DBFF" stop-opacity="{'.22' if glow else '.12'}"/><stop offset="1" stop-color="#7FA2FF" stop-opacity="{'.30' if glow else '.16'}"/></radialGradient>
<clipPath id="c"><circle cx="64" cy="64" r="58"/></clipPath></defs>{gl}
<g transform="translate({off} {off})"><circle cx="64" cy="66" r="58" fill="#050c22" opacity=".28" filter="url(#soft)"/>
<circle cx="64" cy="64" r="58" fill="url(#body)"/>
<ellipse cx="64" cy="22" rx="46" ry="26" fill="url(#sheen)" clip-path="url(#c)"/>
<circle cx="64" cy="64" r="57" fill="none" stroke="url(#rim)" stroke-width="2.5"/>
<g filter="url(#gs)" transform="translate(30 30) scale(.68)">{G[name]}</g></g></svg>'''
FUNC=['community','event','friend','message','notification','party','power','setting','trophy']
CONTENT=['browser','capture_gallery','share_play','tv_video','library','live_from_ps','music','disc','folder']
if __name__=='__main__':
    import sys; out=sys.argv[1]
    for n in FUNC:
        for glow in (False,True):
            sz=152 if glow else 128
            a=svg2rgba(func_svg(n,glow),sz,sz)
            dest = f"{out}/texture/function_icon/{n}.png" if not glow else os.path.join(os.path.dirname(os.path.abspath(__file__)),'extra_glow_icons',f'{n}_glow.png')
            save((np.clip(a,0,1)*255+.5).astype(np.uint8),dest)
    for n in CONTENT:
        a=svg2rgba(content_svg(n),512,512); save((a*255+.5).astype(np.uint8),f"{out}/texture/content_icon/{n}.png")
    a=svg2rgba(overlay_svg(),512,512); save((a*255+.5).astype(np.uint8),f"{out}/texture/content_icon/disc_overlay.png")
    print('icons ok')
