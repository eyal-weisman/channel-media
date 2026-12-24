"""Captions and live size counter for the zoom Short: RGBA frames 1080x420 on stdout (placed at y=150)."""
import sys, os, numpy as np
from PIL import Image, ImageDraw, ImageFont
B='/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf'; B=B if os.path.exists(B) else '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
CAPS=[(0,3.3,"From the biggest thing we know","to the smallest"),(3.8,9.9,"Hercules-Corona Borealis Wall","10 billion light-years, if it is real"),(10.7,14.0,"Milky Way","100,000 light-years"),(14.6,17.6,"Stephenson 2-18","about 2,150 Suns wide, uncertain"),(18.1,20.3,"The Sun","1.4 million km"),(20.8,23.2,"Earth","12,742 km"),(25.6,28.5,"A grain of sand","half a millimeter"),(29.0,32.6,"A virus","100 nanometers"),(33.5,37.0,"An atom","almost all empty space"),(38.0,40.6,"A proton","about 100,000 times smaller"),(41.0,46.1,"A quark","no size ever measured")]
lv=np.loadtxt(sys.argv[1])[:1386]; F={}
def font(s): return F.setdefault(s,ImageFont.truetype(B,s))
def fit(t,s,w=930): l=font(s).getlength(t); return s if l<=w else int(s*w/l)
def num(x): return f"{x:,.0f}" if x>=100 else f"{x:.0f}" if x>=10 else f"{x:.1f}" if x>=1 else f"{x:.2f}"
def size(V):
    LY=9.4607e15
    for u,n in [(LY*1e9,'billion light-years'),(LY*1e6,'million light-years'),(LY,'light-years'),(1e12,'billion km'),(1e9,'million km'),(1e3,'km'),(1,'meters'),(1e-2,'cm'),(1e-3,'mm'),(1e-6,'micrometers'),(1e-9,'nanometers'),(1e-12,'picometers'),(1e-15,'femtometers')]:
        if V>=u*(.1 if n=='mm' else 1): return f"{num(V/u)} {n}"
    x=V/1e-15; d=int(np.ceil(-np.log10(x)))+0; return f"{x:.{max(1,d)}f} femtometers"
def text(d,t,y,s,c,a,b): 
    f=font(s); d.text(((1080-f.getlength(t))/2,y),t,font=f,fill=(*c,int(255*a)),stroke_width=b,stroke_fill=(0,0,0,int(190*a)))
for i in range(1386):
    t=i/30; im=Image.new('RGBA',(1080,420),(0,0,0,0)); d=ImageDraw.Draw(im)
    for a,b,l1,l2 in CAPS:
        if a<=t<=b: al=min(1,(t-a)/.22 if a>0 else 1,(b-t)/.2); text(d,l1,40,fit(l1,76),(255,255,255),al,5); text(d,l2,138,fit(l2,52),(255,210,122),al,4)
    if t>3.7: text(d,'View: '+size(10**lv[i]),232,42,(255,255,255),.95,3)
    if t>3.7: text(d,'Sizes are real. Positions and colors are not.',296,25,(255,255,255),.62,2)
    sys.stdout.buffer.write(im.tobytes())
