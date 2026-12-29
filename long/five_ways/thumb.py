from PIL import Image,ImageDraw,ImageFont,ImageEnhance,ImageFilter
F='/usr/share/fonts/opentype/inter/Inter-Black.otf'
def mk(src,out,crop,l1,l2,x,y,s1,s2):
    im=Image.open(src).convert('RGB').crop(crop).resize((1280,720),Image.LANCZOS); im=ImageEnhance.Color(im).enhance(1.25); im=ImageEnhance.Contrast(im).enhance(1.12)
    g=Image.new('L',(1280,720),0); d=ImageDraw.Draw(g)
    for i in range(760): d.line([(i,0),(i,720)],fill=int(190*(1-i/760)**1.1))
    im=Image.composite(Image.new('RGB',im.size,(0,0,0)),im,g); d=ImageDraw.Draw(im)
    d.text((x,y),l1,font=ImageFont.truetype(F,s1),fill=(255,210,122),stroke_width=9,stroke_fill=(0,0,0)); d.text((x,y+s1*1.02),l2,font=ImageFont.truetype(F,s2),fill='white',stroke_width=9,stroke_fill=(0,0,0),spacing=6); im.save(out,quality=93)
mk('t2.png','th_a.jpg',(300,90,1920,1001),'5 WAYS','EARTH\nENDS',46,130,132,132)
mk('t1.png','th_b.jpg',(0,0,1920,1080),'5 WAYS','EARTH\nENDS',46,130,132,132)
