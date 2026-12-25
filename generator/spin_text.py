"""Captions + live counter for "Earth stops spinning": RGBA 1080x420 at 24 fps on stdout (placed at y=150)."""
import sys, os
from PIL import Image, ImageDraw, ImageFont
B='/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf'; B=B if os.path.exists(B) else '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
TOT=31.4
CAPS=[(0,3.4,"If Earth stopped spinning","the oceans wouldn't"),
      (4.1,9.8,"You're moving right now","1,670 km/h at the equator"),
      (10.1,12.4,"Earth stops","the air doesn't"),
      (12.6,16.6,"4x the strongest gust","ever measured"),
      (17.0,18.9,"Everything loose","is blown away"),
      (19.2,22.7,"The oceans keep going","straight over the land"),
      (23.4,26.6,"Now 1 day","lasts 1 year"),
      (27.0,TOT,"6 months of daylight","6 months of night")]
F={}
def font(s): return F.setdefault(s,ImageFont.truetype(B,s))
def fit(t,s,w=930): l=font(s).getlength(t); return s if l<=w else int(s*w/l)
def text(d,t,y,s,c,a,b):
    f=font(s); d.text(((1080-f.getlength(t))/2,y),t,font=f,fill=(*c,int(255*a)),stroke_width=b,stroke_fill=(0,0,0,int(205*a)))
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(min(1,max(0,(x-a)/(b-a))))
for i in range(int(TOT*24+.5)):
    t=i/24; im=Image.new('RGBA',(1080,420),(0,0,0,0)); d=ImageDraw.Draw(im)
    for a,b,l1,l2 in CAPS:
        if a<=t<=b: al=min(1,(t-a)/.2 if a>0 else 1,(b-t)/.2 if b<TOT else 1); text(d,l1,40,fit(l1,76),(255,255,255),al,5); text(d,l2,138,fit(l2,54),(255,210,122),al,4)
    cnt=None
    if 3.9<=t<12.6: cnt=f'Spin at the equator: {1670*(1-ss(10.1,10.9,t)):,.0f} km/h'
    elif 12.6<=t<23.2: cnt=f'Wind: {1670*ss(12.6,14.2,t):,.0f} km/h'
    elif t>=23.2: n=1+364*ss(23.4,25.2,t); cnt=f'One day = {n:,.0f} days' if n>=1.5 else 'One day = 24 hours'
    if cnt: text(d,cnt,232,44,(255,255,255),.95 if t>=4.1 else (t-3.9)/.2*.95,3)
    text(d,'Simulation. Not to scale',296,25,(255,255,255),.65,2)
    sys.stdout.buffer.write(im.tobytes())
