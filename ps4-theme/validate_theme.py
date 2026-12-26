"""Checks a PS4 theme folder (Image0) before packaging. Usage: python validate_theme.py Image0"""
import sys, os, re, xml.etree.ElementTree as ET
from PIL import Image
root=sys.argv[1] if len(sys.argv)>1 else 'Image0'; errs=[]; ok=0
FUNC=['community','event','friend','message','notification','party','power','setting','trophy']
def img(p,size,mode=None):
    global ok
    f=os.path.join(root,p)
    if not os.path.isfile(f): errs.append(f'missing {p}'); return
    im=Image.open(f)
    if im.format!='PNG': errs.append(f'{p} is not PNG')
    if im.size!=size: errs.append(f'{p} is {im.size}, needs {size}')
    if mode and im.mode!=mode: errs.append(f'{p} mode {im.mode}, expected {mode}')
    ok+=1
img('texture/background/homescreen.png',(1920,1080),'RGB'); img('texture/background/functionscreen.png',(1920,1080),'RGB')
img('texture/preview.png',(1920,1080),'RGB'); img('sce_sys/icon0.png',(512,512)); img('sce_sys/pic1.png',(1920,1080),'RGB')
for n in FUNC: img(f'texture/function_icon/{n}.png',(128,128),'RGBA')
for f in sorted(os.listdir(os.path.join(root,'texture/content_icon'))): img('texture/content_icon/'+f,(512,512),'RGBA')
x=os.path.join(root,'theme.xml')
try:
    t=ET.parse(x).getroot(); g=lambda k:(t.findtext(k) or '').strip()
    if not g('themecolor').isdigit() or not 0<=int(g('themecolor'))<=7: errs.append('theme.xml: themecolor must be 0-7')
    if g('format-version')!='4.0': errs.append('theme.xml: format-version must be 4.0')
    if not g('themecolor'): errs.append('theme.xml: themecolor is required')
    unknown=[c.tag for c in t if c.tag not in {'format-version','themecolor','fontcolor','fontshadowcolor','focuscolor','homebgm-enable'}]
    if unknown: errs.append(f'theme.xml has undocumented tags: {unknown}')
    for k in ['fontcolor','fontshadowcolor','focuscolor']:
        if not re.fullmatch(r'#[0-9A-Fa-f]{8}',g(k)): errs.append(f'theme.xml: {k} must be #AARRGGBB')
    bgm=g('homebgm-enable'); has=os.path.isfile(os.path.join(root,'sound/bgm_home.at9'))
    if bgm=='True' and not has: errs.append('homebgm-enable is True but sound/bgm_home.at9 is missing')
    if has and bgm!='True': print('note: bgm_home.at9 present but homebgm-enable is False (music will not play)')
    ok+=1
except Exception as e: errs.append(f'theme.xml unreadable: {e}')
extra=set(os.listdir(root))-{'sce_sys','scene','sound','texture','theme.xml'}
if extra: errs.append(f'unexpected items at root: {sorted(extra)}')
print(f'{ok} checks passed'); [print('ERROR:',e) for e in errs]; sys.exit(1 if errs else 0)
