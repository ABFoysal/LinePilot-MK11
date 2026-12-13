"""Render a module schematic from a pin/net list and export the BOM."""
from pathlib import Path
import csv
root=Path(__file__).resolve().parents[1]
parts=[
("U1","Arduino Uno R3","USB:USB5 GND:GND 5V:VCC A0:S0 A1:S1 A2:S2 A3:S3 A4:S4 A5:S5 D5:LA D6:LB D7:IN1 D8:IN2 D9:IN3 D10:IN4"),
("U2","L298N bridge module","VS:VM GND:GND 5V:VCC ENA:LA ENB:LB IN1:IN1 IN2:IN2 IN3:IN3 IN4:IN4 OUT1:L+ OUT2:L- OUT3:R+ OUT4:R-"),
("A1","6 analog IR, dark high","+:VCC -:GND L:S0 2:S1 3:S2 4:S3 5:S4 R:S5"),
("B1","6 x AA NiMH","+:BAT -:GND"),
("F1","2 A inline fuse","1:BAT 2:FUSED"),
("SW1","3 A DC switch","1:FUSED 2:VM"),
("U3","5 V 2 A buck","IN:VM GND:GND OUT:USB5"),
("M1","6 V gearmotor L","+:L+ -:L-"),
("M2","6 V gearmotor R","+:R+ -:R-"),
("C1","470 uF 16 V","+:VM -:GND"),
("C2","100 nF ceramic","1:L+ 2:L-"),
("C3","100 nF ceramic","1:R+ 2:R-"),
("R1","10k","1:LA 2:GND"),
("R2","10k","1:LB 2:GND")]
def render(title,parts):
    with (root/'Hardware/bom.csv').open('w',newline='') as f:
        csv.writer(f).writerows([['Ref','Part','Pin:net']]+parts)
    s=['<svg xmlns="http://www.w3.org/2000/svg" width="1200" height="960" font-family="Segoe UI, sans-serif" fill="#18334a"><rect width="100%" height="100%" fill="#f5f8fb"/>',
       f'<text x="32" y="48" font-size="30" font-weight="bold">{title} / Electrical schematic</text>',
       '<text x="32" y="80">REV A    |    Matching labels connect electrically. All grounds common.</text>']
    heights=[110]*3
    nets=[]
    for ref,name,pins in parts:
        col=heights.index(min(heights))
        x,y=30+390*col,heights[col]
        h=55+23*len(pins.split())
        heights[col]+=h+14
        s.append(f'<rect x="{x}" y="{y}" width="244" height="{h}" rx="5" fill="white" stroke="#7894aa"/><text x="{x+10}" y="{y+26}" font-weight="bold">{ref}   {name}</text>')
        for i,p in enumerate(pins.split()):
            pin,n=p.split(':')
            nets.append(n)
            k=y+52+23*i
            s.append(f'<text x="{x+230}" y="{k}" text-anchor="end">{pin}</text><path d="M{x+244} {k-5}h34" stroke="#00796c" stroke-width="2"/><text fill="#00796c" x="{x+282}" y="{k}">{n}</text>')
    assert all(nets.count(n)>1 for n in nets)
    (root/'Hardware/schematic.svg').write_text(''.join(s+['</svg>']).replace('960"',f'{max(heights)+10}"',1))
if __name__=='__main__': render('LinePilot-MK11',parts)
