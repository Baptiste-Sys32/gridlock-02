R"GLSL(
#if defined(P_WALL)&&defined(PARIS)
  // A Paris house on one quad: its front from the pavement to the cornice, or its roof. The three bytes of the vertex say which:
  //   parameter: 0..3 style, see enum HouseStyle, 12 slate 13 zinc 14 tiles; 4: seen from afar, so that what stands out from the wall close by is painted on; 5: no openings; 6: the wall to the yard
  //   emission:  0..3 floors above the ground floor (15: many), 4..7 which of them have a balcony all along: 1 the second, 2 the last, 4 the first, 8 every other one
  //   roughness: how the ground floor is divided, see Facade::unit
  // uv: metres to the right, 64 to a house, and metres above the floor of the first floor.
  if(id==33){
    const vec4 HW[12]=vec4[12](vec4(.46,.75,2.30,.15),vec4(.62,.28,2.55,.24),vec4(.53,.42,2.37,.17),vec4(.56,.40,2.40,.17),vec4(.48,.62,2.27,.15),vec4(.62,.20,2.50,.26),vec4(.62,.20,2.42,.24),vec4(.66,.72,2.42,.13),vec4(.86,.62,2.38,.15),vec4(1.05,.85,2.35,.10),vec4(.80,.75,2.35,.08),vec4(.74,.14,2.30,.13));      // half width, sill, head, depth of the reveal
    const vec2 HP[12]=vec2[12](vec2(2.,2.7),vec2(2.909091,3.25),vec2(2.461538,2.95),vec2(2.56,3.),vec2(2.285714,2.75),vec2(2.782609,3.2),vec2(2.782609,3.1),vec2(2.666667,2.9),vec2(3.047619,3.),vec2(3.2,2.8),vec2(2.56,2.85),vec2(3.047619,2.95));      // a bay goes a whole number of times into 64 metres
    const vec3 SC[12]=vec3[12](vec3(.030,.095,.050),vec3(.150,.018,.014),vec3(.020,.045,.120),vec3(.075,.036,.016),vec3(.016,.017,.018),vec3(.020,.105,.110),vec3(.420,.390,.310),vec3(.200,.105,.020),vec3(.090,.014,.030),vec3(.190,.200,.190),vec3(.024,.060,.034),vec3(.520,.240,.030));      // shop fronts, as Facade::PAINT has them
    int v8=vId>>8,st=v8&15,n=(vId>>16)&15,bal=(vId>>20)&15,L=int(vC.a*255.+.5); bool aw=(v8&16)!=0,blank=(v8&32)!=0,yard=(v8&64)!=0; emi=vec3(0.); rough=.88;
    float S64=floor(uv.x/64.),bh=h11(mod(S64,29.)*1.7+3.),x0=uv.x-S64*64.,day=uPal[16].w; brick=false; stone=false;
    if(st>11){
      float g=texture(uNoise,uv*.9).b,l=ns(uv*.05+bh),str=ns(vec2(uv.x*.9+bh*7.,uv.y*.06));
      if(st==12){ vec2 b=uv/vec2(.22,.13),fb=f2/vec2(.22,.13); float rw=floor(b.y); b.x+=.5*mod(rw,2.); float fs=smoothstep(.25,.9,fb.y),v=mix(h21(vec2(floor(b.x),rw)),.5,fs); alb*=(.74+.40*v)*(.84+.30*l)*(1.-.40*max(pline(b.y,.05,fb.y),pline(b.x,.03,fb.x))); rough=.50; }
      else if(st==13){ float sm=pline(uv.x/.62,.030,f2.x/.62),sh2=h11(floor(uv.x/.62)*1.3+floor(uv.y/2.)*7.),fs=smoothstep(.3,1.,f2.x/.62); alb*=(.88+.22*mix(sh2,.5,fs))*(.86+.24*l)*(.94+.12*g); alb*=1.+.35*sm-.5*pline((uv.x-.03)/.62,.022,f2.x/.62); alb*=1.-.30*pline(uv.y/2.,.006,f2.y/2.); rough=.42; metal=.12; }
      else { vec2 b=uv/vec2(.17,.12),fb=f2/vec2(.17,.12); float rw=floor(b.y); b.x+=.5*mod(rw,2.); float fs=smoothstep(.25,.9,fb.y),v=mix(h21(vec2(floor(b.x),rw)),.5,fs); alb*=(.66+.56*v)*(.80+.36*l)*(1.-.45*pline(b.y,.09,fb.y)); alb=mix(alb,vec3(.10,.095,.075),smoothstep(.55,.8,l*.7+g*.3)*.45); rough=.90; }
      alb*=1.-.22*smoothstep(.45,.75,str);
      if(aw&&bal>0){                               // dormers, one over each window; bal: which bay
        float px=bal==1?2.909091:bal==2?2.782609:bal==3?2.56:2.461538,bx=floor(x0/px); vec2 q=vec2(x0-(bx+.5)*px,uv.y); float ck=inside(q,vec2(-.62,.30),vec2(.62,2.25),f2),wn=inside(q,vec2(-.40,.55),vec2(.40,1.98),f2),lit=step(1.-uHomes*.8,h21(vec2(bx,S64)*1.7+3.1));
        alb=mix(alb,vec3(.42,.39,.33),ck*(1.-.4*bar(q.y,2.2,.10,f2.y))); alb*=1.-.45*inside(q,vec2(.62,.30),vec2(.95,2.1),f2); glass=mix(vec3(.030,.034,.044)*day,vec3(1.,.72,.42)*uGain*.30,lit)*.9+ENV(reflect(-V,N),.3)*.12; pane=wn*.80; }
    } else {
      vec4 w=HW[st]; vec2 P=HP[st]; vec3 R3=normalize(cross(vec3(0,1,0),N)+vec3(1e-4,0,0)),d=vec3(dot(-V,R3),-V.y,max(dot(V,N),.05)),sl=vec3(dot(uSun,R3),uSun.y,-dot(uSun,N)); sh=dot(N,uSun)>0.?shadowAt(vP,Ng):0.;
      bool gr=uv.y<0.,cut=!yard&&(st==1||st==5||st==6),plas=yard||st==0||(st>=2&&st<=4); float top=n<15?float(n-1):99.,bx=floor(x0/P.x),fl=gr?-1.:min(floor(uv.y/P.y),top); vec2 id2=vec2(bx+S64*40.,fl),q=vec2(x0-(bx+.5)*P.x,gr?hY-.14:uv.y-fl*P.y),lo=vec2(-w.x,w.y),up=vec2(w.x,w.z);
      float r=h21(id2*1.37+7.3),far=smoothstep(.40,1.,max(f2.x/P.x,f2.y/P.y)),near=1.-smoothstep(.05,.14,fw),deep=w.w,arch=0.; vec3 base=alb,iron=vec3(.018,.020,.021);
      float over=uv.y-(top+1.)*P.y;                // above the last floor: a parapet
      int kind=blank||over>0.?3:0,bi=int(bx),dr=(L&64)!=0?-1:L&3,un=(bi+((L>>2)&1))>>1; bool low=st>=9;
      if(kind==0&&gr){ kind=bi==dr?1:(L&128)!=0?(aw?2:3):0; if(yard) kind=bi%3==1?1:0; lo=vec2(-.52,low?.95:1.05); up=vec2(.52,low?2.45:2.75); deep=.20;
        if(kind==1){ float hw=cut&&!yard?1.12:low?1.05:.62; lo=vec2(-hw,-.6); up=vec2(hw,cut&&!yard?3.05:low?2.5:2.45); deep=cut?.38:.22; arch=cut&&!yard&&bh<.75?.62:0.; } }
      else if(kind==0&&cut){ if(fl==top) up.y-=.30; else if(fl==1.) up.y+=.12; }
      bool own=st!=9&&(st!=11||(bal&8)!=0),band=own&&!yard&&!gr&&((fl==1.&&(bal&1)!=0)||(fl==top&&(bal&2)!=0)||(fl==0.&&(bal&4)!=0)||((bal&8)!=0&&mod(fl,2.)==1.)),bandUp=own&&!yard&&((fl==0.&&(bal&1)!=0)||(fl==top-1.&&(bal&2)!=0)||(fl==-1.&&(bal&4)!=0)||((bal&8)!=0&&mod(fl,2.)==0.&&fl<top));
      float lod=max(log2(fw*2.2),0.),cs=exp2(floor(lod)),share=clamp(uHomes*(gr?.5:1.),0.,.96); vec2 lc=floor(id2/cs); float lit=mix(step(1.-share,h21(lc*2.13+.7)),share,1.-1./(cs*mix(1.,2.,fract(lod))));
      vec3 lightA=ambient(N,hY),lightS=uSunCol*max(dot(N,uSun),0.); vec2 g=q+d.xy/d.z*deep*near; float mean=(up.x-lo.x)*(up.y-lo.y)/(P.x*P.y),shk=0.; vec3 shc=base;
      // ---- openings
      if(kind==0||kind==1){
        open=inside(q,lo,up,f2); pane=open*inside(g,lo,up,f2);
        if(arch>0.){ float sp=up.y-arch; vec2 e=vec2(q.x/up.x,max(q.y-sp,0.)/arch),e2=vec2(g.x/up.x,max(g.y-sp,0.)/arch); float a1=1.-smoothstep(1.-fw,1.+fw,length(e)),a2=1.-smoothstep(1.-fw,1.+fw,length(e2)); open*=q.y>sp?a1:1.; pane=open*inside(g,lo,up,f2)*(g.y>sp?a2:1.); }
        open=mix(open,mean,far); pane=mix(pane,mean*.93,far);
        float shg=sh; if(near>0.&&sh>0.&&sl.z<0.){ vec2 s3=g+sl.xy/max(-sl.z,.04)*deep; shg*=mix(1.,inside(s3,lo,up,vec2(.03)),near); }
        float jam=clamp(open-pane,0.,1.);
        if(kind==1){                               // a street door: two leaves with panels, painted long ago
          const vec3 DC[6]=vec3[6](vec3(.022,.070,.040),vec3(.080,.034,.016),vec3(.018,.034,.080),vec3(.030,.030,.030),vec3(.095,.012,.012),vec3(.150,.110,.060)); vec3 dc=yard?vec3(.16,.13,.10):DC[int(h11(bh*41.)*5.99)]; vec2 e=g; float hgt=up.y,fan=st==5||st==6||st==3?2.35:9.;
          float lw=up.x*(up.x>.8?1.:2.),lx=up.x>.8?abs(e.x):e.x+up.x,pn=0.; vec2 c=vec2(lx/lw,e.y/2.35); vec2 pq=vec2(abs(c.x-.52)*lw,abs(fract(c.y*3.+.04)-.52)*.78); float inP=1.-smoothstep(lw*.30,lw*.30+.02+fw,pq.x)*1.; inP*=1.-smoothstep(.27,.29+fw,pq.y); pn=inP;
          float edge_=(smoothstep(lw*.25,lw*.30,pq.x)+smoothstep(.23,.27,pq.y))*inP; vec3 lc3=dc*(.80+.35*ns(g*vec2(1.7,.25)+bh))*(1.-.30*edge_*near)*(1.+.18*pn); lc3*=1.-.75*bar(lx,0.,.010,f2.x)*step(.8,up.x);
          lc3=mix(lc3,vec3(.45,.33,.12),smoothstep(.035+fw,.03,length(vec2(lx-lw*.10-.03,e.y-1.08)))*near); float shade=mix(.62,1.,clamp((up.y-g.y)*.8,0.,1.)); vec3 lc4=lc3*(lightA*.75*shade+lightS*shg);
          if(e.y>fan&&kind==1){ vec3 fg=mix(vec3(.03,.034,.04)*day,vec3(1.,.72,.42)*uGain*.35,step(.45,bh)*step(.02,uHomes)); float fb=max(bar(e.y,fan+.03,.04,f2.y),pline(atan(e.x,e.y-fan+.1)/.52,.03,.03)); lc4=mix(fg+ENV(reflect(-V,N),.1)*.10,lc3*(lightA+lightS*shg),fb); }
          glass=lc4; dye=lc3*(e.y>fan?max(bar(e.y,fan+.03,.04,f2.y),pline(atan(e.x,e.y-fan+.1)/.52,.03,.03)):1.); rough=.6;
        } else {
          float shut_=plas||st==1?1.:0.; bool closed=h11(r*29.)<(gr?.34:cut?.07:.09)&&st<7;
          vec3 sc=bh<.16?vec3(.30,.36,.36):bh<.30?vec3(.24,.31,.26):bh<.40?vec3(.34,.32,.27):bh<.46?vec3(.13,.075,.04):vec3(.60,.59,.54); if(yard) sc=vec3(.52,.51,.47);
          if(closed){                              // shutters drawn: slats across the whole opening
            float s=fract(g.y/.055),k=smoothstep(.030,.010,f2.y); vec3 c=sc*(.92-.40*k*smoothstep(.55,1.,s))*(1.-.6*bar(g.x,0.,.008,f2.x))*(1.-.35*max(bar(abs(g.x),up.x*.5,.012,f2.x),0.)); glass=c*(lightA*.82+lightS*shg); dye=c; if(lit>.5) glass+=vec3(1.,.72,.42)*uGain*.05*k*step(s,.18);
          } else {
            glass=windowCol(g,lo,up,r,d,N,V,shg,fw,lit,0.,far);
            vec2 e=g,dm=up-lo; float fr=1.-inside(e,lo+vec2(.055,.055),up-vec2(.055),f2); vec3 fc=h11(bh*17.)<.62?vec3(.60,.585,.53):h11(bh*17.)<.84?vec3(.36,.37,.35):vec3(.12,.075,.045);
            if(st<=6){ fr=max(fr,bar(e.x,0.,.050,f2.x)); float t=(e.y-lo.y)/dm.y; float k=st==0?4.:3.; fr=max(fr,pline(t*k,.022,f2.y/dm.y*k)*.9); if(lo.y<.6) fr=max(fr,1.-above(lo.y+.36,e.y,f2.y)); }
            else if(st==7){ fr=max(fr,max(bar(e.x,0.,.04,f2.x),bar(e.y,mix(lo.y,up.y,.68),.022,f2.y))); fc=vec3(.55,.54,.50); }
            else if(st==8){ fr=max(fr,bar(abs(e.x),.36,.03,f2.x)); fc=vec3(.20,.21,.21); }
            else if(st==9){ fr=max(fr,max(bar(e.x,.0,.03,f2.x),bar(e.x,-.70,.02,f2.x))); fc=vec3(.42,.43,.42); }
            else if(st==11){ fr=max(fr,bar(e.x,0.,.045,f2.x)); fc=bh<.5?vec3(.08,.085,.09):vec3(.55); }
            fr=mix(fr,st<=6?.27:.16,far); vec2 tl=(h22(id2+bh*9.)-.5)*.014*(1.-far); float wob=(nsl(g*vec2(.055,.04)+r,3.)-.5)*.03*near; vec3 n2=normalize(N+R3*(tl.x+wob)+vec3(0,1,0)*(tl.y+wob*.6)),R=reflect(-V,n2); float F=.05+.95*pow(1.-clamp(dot(N,V),0.,1.),5.); F=mix(F,1.,.11);
            glass=mix(glass,ENV(R,mix(.14,.40,smoothstep(.03,.25,fw))),F)+uSunCol*pow(max(dot(R,uSun),0.),mix(900.,120.,far))*shg*mix(7.,1.2,far); glass=mix(glass,fc*(lightA*.8+lightS*shg),fr); dye=fc*fr;
            if(st>=9&&!gr&&fract(r*7.7)<.30){ float dn=mix(.25,1.,fract(r*31.)),bl=above(up.y-dm.y*dn,g.y,f2.y); bl*=1.-far*.4; vec3 bc=vec3(.55,.54,.50)*mix(.85+.15*smoothstep(.2,.4,abs(fract(g.y/.05)-.5)),.91,smoothstep(.012,.030,f2.y)); glass=mix(glass,bc*(lightA*.8+lightS*shg),bl); dye=mix(dye,bc,bl); }      // roller blinds
          }
          // shutters folded back against the wall
          if(plas||(st==1&&bh<.7)){ float sw=min(up.x*.90,P.x*.5-up.x-.03),ax=abs(q.x)-up.x-.03; float sp=inside(vec2(ax,q.y),vec2(0.,lo.y-.02),vec2(sw,up.y+.02),f2); if(gr||(yard&&h11(r*3.)<.4)) sp=0.; sp*=(bh<.90&&!closed)?1.:0.;
            if(sp>.004){ float s=fract(q.y/.055),k=smoothstep(.030,.010,f2.y),rl=1.-inside(vec2(ax,q.y),vec2(.045,lo.y+.06),vec2(sw-.045,up.y-.06),f2); rl=max(rl,bar(q.y,(lo.y+up.y)*.5,.045,f2.y)); vec3 c=sc*mix(1.-.42*k*smoothstep(.5,1.,s)-.10*(1.-k),1.,rl)*(.92+.12*ns(q*.3+r)); shc=c; shk=sp; }
            float sd=inside(vec2(ax,q.y),vec2(sw,lo.y-.05),vec2(sw+.045,up.y),f2)+inside(vec2(ax,q.y),vec2(0.,lo.y-.075),vec2(sw,lo.y-.02),f2); if(sp<.5&&!closed&&!gr&&bh<.90) alb*=1.-.42*min(sd,1.)*near; }
        }
        if(jam>.01){ vec3 jn=g.x>up.x?-R3:g.x<lo.x?R3:g.y>up.y?vec3(0,-1,0):vec3(0,1,0); alb=mix(alb,base*.92,jam/max(1.-pane,.02)); N=normalize(mix(N,jn,jam)); }
      } else if(kind==2){                          // a shop from afar, in the colours it has close by
        vec3 c=SC[(L*7+un*5)%12]; float y=q.y; float bd=inside(vec2(0.,y),vec2(-1.,-1.),vec2(1.,3.25),vec2(.1,f2.y)),gl=inside(vec2(0.,y),vec2(-1.,.55),vec2(1.,2.50),vec2(.1,f2.y))*(1.-bar(abs(q.x),P.x*.5,.10,f2.x)); alb=mix(alb,c,bd); alb=mix(alb,mix(c,vec3(.62,.56,.40),.75),bar(y,2.86,.13,f2.y)*step(abs(q.x),P.x*.36)*.45);
        bool cl=((L*5+un*3)%7)<3; vec3 cc=((L+un)%5)<2?vec3(.42,.38,.30):SC[(L*3+un*5)%5]*1.6; float aw2=cl?inside(vec2(0.,y),vec2(-1.,2.18),vec2(1.,2.98),vec2(.1,f2.y)):0.; alb=mix(alb,cc*(1.25-.3*(y-2.18)),aw2);
        float F=.05+.95*pow(1.-clamp(dot(N,V),0.,1.),5.); F=mix(F,1.,.12); glass=mix(mix(vec3(.060,.055,.045)*day,vec3(1.,.80,.55)*uGain*.42,.75),ENV(reflect(-V,N),.25),F); pane=gl*(1.-aw2)*.94; if(cl) glass*=.80; rough=.6;
      }
      float solid_=1.-clamp(open,0.,1.); if(kind==2) solid_=0.;
      // ---- the wall itself
      float hb=0.;
      if(solid_>.01){
        float gn=texture(uNoise,uv*1.1).b,l=ns(uv*.031+bh*3.),m=ns(uv*.13+.4),tr=0.,dk=0.;
        if(cut){ vec2 bs=vec2(.92,.40),b=vec2(x0,uv.y)/bs; b.x+=.5*mod(floor(b.y),2.); float fs=smoothstep(.3,1.,max(f2.x/bs.x,f2.y/bs.y)),jx=pline(b.x,.004/bs.x,f2.x/bs.x),jy=pline(b.y,.0045/bs.y,f2.y/bs.y); alb*=.91+.15*mix(h21(floor(b)+S64),.5,fs); alb*=1.-.30*max(jx,jy)*near;
          if(st!=1?(gr||fl==0.):gr){ float gv=pline(uv.y/.40+.0,.050,f2.y/.40),hl=pline((uv.y-.030)/.40,.018,f2.y/.40); alb*=1.-.48*gv; alb*=1.+.10*hl; } }      // deep joints across the lower floors
        else if(plas) alb*=.93+.10*gn;
        else if(st>=8){ float jt=max(pline(x0/P.x,.0022,f2.x/P.x),pline(uv.y/P.y,.0026,f2.y/P.y)); alb*=(1.-.35*jt)*(.92+.12*gn); }
        if(!yard){
          if(st==1||st==3||st==5||st==6){ float bd=!gr&&fl<=top?bar(q.y,.07,.07,f2.y):0.; if(fl==0.) bd=max(bd,bar(q.y,.10,.10,f2.y)); tr=max(tr,bd); dk=max(dk,smoothstep(P.y-.16,P.y-.02,q.y)*step(fl,top-.5)*.32); }      // a course at every floor, and the shade beneath it
          if(kind==0&&!gr&&(st==1||st==3||cut)){ float fm=inside(q,lo-vec2(.15,.0),up+vec2(.15,.15),f2); tr=max(tr,fm); dk=max(dk,.38*inside(q,vec2(up.x+.15,lo.y),vec2(up.x+.19,up.y+.13),f2)*near);
            if(cut&&fl<=1.&&top>2.){ float cp=inside(q,vec2(lo.x-.30,up.y+.22),vec2(up.x+.30,up.y+.35),f2); tr=max(tr,cp); dk=max(dk,.5*inside(q,vec2(lo.x-.26,up.y+.13),vec2(up.x+.26,up.y+.22),f2)); }
            tr=max(tr,inside(q,vec2(-.10,up.y),vec2(.10,up.y+.21),f2)); }
          if(kind==0&&(plas||st==7)&&!gr){ float sil=inside(q,vec2(lo.x-.10,lo.y-.10),vec2(up.x+.10,lo.y),f2); tr=max(tr,sil); dk=max(dk,.45*inside(q,vec2(lo.x-.08,lo.y-.16),vec2(up.x+.08,lo.y-.10),f2)); if(st==3||st==2) tr=max(tr,inside(q,lo-vec2(.10,0.),up+vec2(.10,.12),f2)); }
          if(st==7){ float ln=kind==0?inside(q,vec2(lo.x-.18,up.y),vec2(up.x+.18,up.y+.20),f2):0.,cr=bar(q.y,.09,.09,f2.y)*(gr?0.:1.); brick=max(ln,max(cr,tr))<.5; if(brick) alb*=(mod(bx,2.)<1.?1.:.88); else alb=mix(alb,vec3(.40,.37,.31),.85); tr=0.; }
          if(cut&&fl==top&&!gr){ float dn=inside(vec2(abs(fract(x0/.34)-.5)*.34,q.y),vec2(-.1,P.y-.52),vec2(.085,P.y-.34),f2); dk=max(dk,(1.-dn)*.34*bar(q.y,P.y-.43,.09,f2.y)); }      // a row of small blocks under the cornice
          if(st==9||st==11){ bool lg=st==9?mod(bx+floor(bh*3.),3.)>.5:(bal&8)==0&&mod(bx+fl,2.)<1.; if(lg&&!gr&&kind!=3&&bal!=0){ float pr=inside(q,vec2(-P.x*.5+.06,.04),vec2(P.x*.5-.06,1.02),f2); vec3 pc=st==11?vec3(.10,.11,.12):bh<.3?vec3(.10,.20,.30):bh<.5?vec3(.42,.20,.06):bh<.65?vec3(.30,.05,.04):vec3(.40,.39,.35); alb=mix(alb*.62,pc,pr); pane*=1.-pr; dk=max(dk,(1.-pr)*.35); } }
        }
        if(gr){ float pl=1.-above(.50,q.y,f2.y); alb=mix(alb,base*.70*vec3(.96,.98,1.),pl*.8); alb*=1.-.22*smoothstep(1.3,0.,q.y)*(.5+m); }
        if(tr>0.&&st!=7) alb=mix(alb,base*1.13,min(tr,1.)*.85);
        alb*=1.-dk; alb*=(.84+.20*l)*(.90+.18*m); float str=ns(vec2(x0*.9+r*3.,uv.y*.05)); if(st!=11) alb*=1.-(plas?.24:.16)*smoothstep(.45,.75,str)*(kind==0?step(abs(q.x),up.x+.12)*smoothstep(lo.y,lo.y-.9,q.y)*step(q.y,lo.y):.5)*(1.-far); alb*=1.-.14*smoothstep(.55,.85,ns(vec2(x0*.21,uv.y*.018)+bh));      // rain under the sills, soot down the wall
        hb=(gn*.25*close+tr*.6)*solid_;
      }
      if(hi&&near>0.){ vec3 nb=bump(N,hb,.0035*near); if(solid_>.01) N=nb; }      // the slope is taken out here: next to an opening the neighbour pixel has no height in there
      alb=mix(alb,shc,shk); if(shk>.5) brick=false;
      // ---- iron
      if(kind==0&&!gr&&!yard&&!band&&lo.y<.60&&st<=6){ float t=1.02,bx1=inside(q,vec2(lo.x-.02,lo.y-.02),vec2(up.x+.02,t),f2),k=smoothstep(.09,.03,fw),b=max(pline(q.x/.115,.075,f2.x/.115),max(bar(q.y,t-.025,.028,f2.y),bar(q.y,lo.y+.04,.014,f2.y))); vec2 o=vec2((fract(q.x/.23)-.5)*.23,q.y-(st>=5?.62:.80)); b=max(b,smoothstep(.012+fw*.6,.004,abs(length(o)-.075))); b=mix(.42,b,k)*bx1; alb=mix(alb,iron,b); pane*=1.-b; open=max(open*(1.-b),0.); }
      if(st==11&&kind==0&&!gr&&!yard&&!band){ float b=inside(q,vec2(lo.x,lo.y),vec2(up.x,1.02),f2)*mix(.35,max(pline(q.x/.10,.08,f2.x/.10),bar(q.y,1.,.02,f2.y)),smoothstep(.09,.03,fw)); alb=mix(alb,iron*2.,b); pane*=1.-b; }
      if(gr&&kind==0&&h11(bh*13.)<.55){ float b=inside(q,lo,up,f2)*mix(.22,max(pline(q.x/.13,.07,f2.x/.13),pline(q.y/.85,.012,f2.y/.85)),smoothstep(.09,.03,fw)); alb=mix(alb,iron,b); pane*=1.-b; }
      if(aw){                                      // a balcony along the whole front, and its shade on the floor below
        if(band){ float rl=inside(vec2(0.,q.y),vec2(-1.,.02),vec2(1.,1.),vec2(.1,f2.y))*.46; rl=max(rl,bar(q.y,.98,.03,f2.y)*.9); alb=mix(alb,iron,rl); pane*=1.-rl; }
        if(bandUp){ float sb=bar(q.y,P.y-.10,.10,f2.y); if(gr) sb=0.; alb=mix(alb,base*1.12,sb); pane*=1.-sb; float ly=(gr?-uv.y:P.y-q.y)-.2,s=sh>0.&&sl.z<0.?.72*sl.y/max(-sl.z,.10):.0; float sd=ly>0.?max(1.-smoothstep(s-.05,s+.10,ly),0.):0.; sunk*=1.-sd*.92; glass*=1.-.35*sd; alb*=1.-.25*smoothstep(1.1,0.,ly)*step(0.,ly); }
      }
    }
  }
  // Cut stone of a landmark. parameter: the height of a course in metres, 0 for sculpture and mouldings; emission: floodlights from below, at night only.
  if(id==34){
    float g=texture(uNoise,uv*.9).b,l=ns(uv*.11+vP.xz*.03),str=ns(vec2((vP.x+vP.z)*1.3,vP.y*.06)),hb=g*.25*close; alb*=.84+.16*l+.10*g;
    if(par>.02){ vec2 bs=vec2(par*2.1,par),b=uv/bs; b.x+=.5*mod(floor(b.y),2.); float fs=smoothstep(.3,1.,max(f2.x/bs.x,f2.y/bs.y)),j=max(pline(b.x,.006/bs.x,f2.x/bs.x),pline(b.y,.007/bs.y,f2.y/bs.y)); alb*=.95+.10*mix(h21(floor(b)+7.),.5,fs); alb*=1.-.34*j; hb-=j; }
    alb*=1.-.20*smoothstep(.5,.8,str)*(1.-abs(N.y)); alb*=mix(1.,.80,smoothstep(.2,.9,-N.y)); rough=.86; emi=alb*vec3(1.,.70,.38)*(em*uNight*(.70-.40*N.y+.35*ns(vec2(vP.x+vP.z,vP.y)*.07))); if(hi) N=bump(N,hb,.003);
  }
  // A wall of bones: the ends of thigh bones lie in rows like bricks, every ten rows there is one of skulls.
  if(id==36){
    vec2 g=vec2(.078,.062); float far_=smoothstep(.35,1.1,max(f2.x/g.x,f2.y/g.y)),band=.80,v=mod(uv.y+.12,band),in_=step(v,.17);
    vec2 b=uv/g; b.x+=.5*mod(floor(b.y),2.); vec2 c=floor(b),q=fract(b)-.5+.16*(vec2(h21(c),h21(c+31.7))-.5); q.x=abs(q.x); float r=length(vec2(q.x*.8-.13,q.y*.92)),kn=1.-smoothstep(.16,.42,r);
    vec2 k=vec2(uv.x/.158,(v-.085)/.17); float n=floor(k.x); k.x=fract(k.x)-.5+.05*(h21(vec2(n,floor(uv.y/band)))-.5); vec2 e=vec2(abs(k.x),k.y);
    float head=1.-smoothstep(.40,.50,length(vec2(k.x*1.02,k.y-.04))),jaw=(1.-smoothstep(.20,.27,e.x))*step(-.48,k.y)*step(k.y,.0),sk=max(head,jaw),eye=1.-smoothstep(.09,.13,length(e-vec2(.17,-.02))),nose=1.-smoothstep(.04,.07,length(vec2(k.x,(k.y+.19)*.7))),teeth=step(k.y,-.33)*step(.5,fract(k.x*14.));
    float hb=mix(kn,sk*sqrt(max(0.,1.-dot(k,k)*2.4))-.8*max(eye,nose),in_),lit=mix(kn,sk*(1.-.86*max(eye,nose))*(1.-.35*teeth),in_);
    alb*=mix(.10+.90*lit,.62,far_)*(.82+.30*mix(h21(c+3.),h21(vec2(n,7.)),in_)); alb*=.78+.34*ns(uv*.9); alb=mix(alb,alb*vec3(.86,.92,.74),smoothstep(.55,.8,ns(uv*.45+9.))); rough=.8; if(hi) N=bump(N,hb*(1.-far_),.010);
  }
#endif
)GLSL"
