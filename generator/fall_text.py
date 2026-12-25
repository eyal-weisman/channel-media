"""Captions + counters for "fall into a black hole": RGBA 1080x420 at 24 fps on stdout (placed at y=150)."""
import sys, os
from PIL import Image, ImageDraw, ImageFont
B='/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf'; B=B if os.path.exists(B) else '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
CAPS=[(0,3.8,"Inside this black hole","you last 12.8 seconds"),(4.5,8.3,"4 million Suns","in one black hole"),(8.6,12.6,"The sea goes first","then you"),(16.7,19.4,"Then the whole Earth","torn into a stream"),(19.8,23.7,"Time slows down","from far away, you look frozen"),(24.0,27.1,"Almost light speed","there is no way back")]
F={}
def font(s): return F.setdefault(s,ImageFont.truetype(B,s))
def fit(t,s,w=930): l=font(s).getlength(t); return s if l<=w else int(s*w/l)
def text(d,t,y,s,c,a,b):
    f=font(s); d.text(((1080-f.getlength(t))/2,y),t,font=f,fill=(*c,int(255*a)),stroke_width=b,stroke_fill=(0,0,0,int(205*a)))
for i in range(int(30.7*24+.5)):
    t=i/24; c=t-4.3; im=Image.new('RGBA',(1080,420),(0,0,0,0)); d=ImageDraw.Draw(im)
    for a,b,l1,l2 in CAPS:
        if a<=t<=b: al=min(1,(t-a)/.22 if a>0 else 1,(b-t)/.2); text(d,l1,40,fit(l1,76),(255,255,255),al,5); text(d,l2,138,fit(l2,54),(255,210,122),al,4)
    if 4.3<t<27.2:
        D=100e6*(1-c/22.9)**1.5; text(d,f'{D/1e6:.1f} million km to the edge' if D>=1e6 else f'{D:,.0f} km to the edge',232,44,(255,255,255),.95,3)
    if t>=27.2: s=max(0,12.8*(1-(t-27.2)/3.3)); text(d,f'{s:.1f}',60,150,(255,255,255),1,6); text(d,'seconds left',236,50,(255,210,122),1,4)
    text(d,'Simulation. Not to scale',296,25,(255,255,255),.65,2)
    sys.stdout.buffer.write(im.tobytes())
