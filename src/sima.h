// Skin diffusion and reflectance in atlas coordinates. Keep hair and neck separate.
#define SIMA_SKIN \
"}else{" \
"highp vec2 st=uv;" \
"float neck=1.-step(0.,landmarks.z);" \
"float hair=max(1.-step(.96,c.a),step(649.5,landmarks.w)*(1.-step(650.5,landmarks.w))*(1.-neck));" \
"float bias=-.39+2.84*smoothstep(.96,.97,c.a)*(1.-smoothstep(.973,.999,c.a));" \
"vec3 face=texture2D(image,st,bias).rgb;" \
"float turn=clamp(q.z,0.,1.),edge=1.-turn;" \
"vec2 feature=st*landmarks.w-landmarks.xy;" \
"float x=abs(feature.x),y=feature.y;" \
"float orbit=1.-smoothstep(14.,22.,abs(x-39.));" \
"float blink=smoothstep(.23,.89,expression.x)*orbit*smoothstep(-12.,-6.5,y)*(1.-smoothstep(3.,10.,y));" \
"if(blink>.005&&hair<.5&&neck<.5){" \
"vec3 lidSkin=texture2D(image,vec2(st.x,(landmarks.y+27.)/landmarks.w),1.6).rgb;" \
"face=mix(face,lidSkin*vec3(.678,.582,.55),blink*.763);" \
"}" \
"float incidence=dot(q,vec3(-.70,.49,.513));" \
"float side=max(dot(q,vec3(.865,.41,-.279)),0.);" \
"float sun=max(dot(q,vec3(-.813,.436,-.39)),0.);" \
"float shine=max(dot(q,vec3(-.402,.272,.874)),0.);" \
"float crest=side*side;" \
"vec3 rim=vec3(.36,.62,.93)*crest+vec3(1.,.62,.32)*sun*sun;" \
"if(hair>.5){" \
"float strand=.52+.29*sin(st.x*1384.+.55*st.y)+.19*sin(st.x*430.+.78*st.y);" \
"float line=1.-min(1.,abs(q.y-.29+.14*q.x));" \
"float gloss=pow(line,6.)*(.34+.66*turn);" \
"vec3 value=face*c.rgb*vec3(.97,.92,.94)*(.42+.67*smoothstep(-.48,.94,incidence));" \
"value+=vec3(.183,.165,.161)*(.31+strand*.95)*gloss;" \
"c.rgb=value+rim*(.153+.32*edge)*(.61+.57*strand)+edgeTint*.029;" \
"}else{" \
"float skin=1.-neck;" \
"float cheek=skin*(1.-smoothstep(.12,1.,length((vec2(x,y)-vec2(48.,32.))/vec2(37.,30.))));" \
"float nose=skin*(1.-smoothstep(5.,19.,x))*(1.-smoothstep(19.,40.,abs(y-27.)));" \
"float lip=skin*(1.-smoothstep(16.,33.,x))*(1.-smoothstep(4.,12.,abs(y-landmarks.z)));" \
"float socket=skin*orbit*(1.-smoothstep(5.,22.,abs(y)));" \
"float flesh=smoothstep(.18,.59,face.r);" \
"float below=1.-smoothstep(-.64,.17,q.y);" \
"vec3 low=texture2D(image,st,1.42).rgb;" \
"vec3 diff=face-low;" \
"float grain=dot(diff,vec3(.27,.6,.13));" \
"float smoothSkin=flesh*(1.-.79*socket)*(1.-.78*lip);" \
"vec3 albedo=face+diff*(.14-.29*smoothSkin);" \
"float lower=skin*orbit*smoothstep(4.,12.,y)*(1.-smoothstep(13.,29.,y));" \
"albedo+=lower*vec3(.022,.037,.021);" \
"albedo+=smoothSkin*vec3(.018,.017,.03);" \
"float luma=dot(albedo,vec3(.30,.59,.11));" \
"albedo=mix(albedo,vec3(luma),.09);" \
"float inner=skin*step(500.,landmarks.x)*step(460.,landmarks.y)*(1.-smoothstep(3.,14.,abs(x-22.+.21*(y-16.))))*smoothstep(4.,13.,y)*(1.-smoothstep(21.,35.,y));" \
"albedo+=inner*vec3(.052,.045,.023);" \
"incidence=mix(incidence,.36+.24*turn,.48*inner);" \
"float key=smoothstep(-.41,.96,incidence);" \
"float soft=smoothstep(-.62,.84,incidence);" \
"float horizon=soft-key;" \
"float upLight=max(0.,dot(q,vec3(.822,.466,.326)));" \
"float tissue=flesh*clamp(1.-.24*socket,0.,1.);" \
"vec3 cool=vec3(.245,.302,.389)+vec3(.282,.349,.426)*upLight*upLight;" \
"vec3 irradiance=cool+vec3(1.042,.898,.754)*key+.058*turn;" \
"irradiance+=tissue*(vec3(.398,.134,.068)*horizon+vec3(.029,.004,.001)*cheek);" \
"irradiance+=vec3(.179,.083,.06)*below+edgeTint*.122;" \
"float occlude=.69+.31*smoothstep(-52.,-16.,y)-.135*smoothstep(103.,140.,y);" \
"float brow=(1.-smoothstep(-42.,-9.,y));" \
"irradiance*=mix(occlude*(1.-.18*brow),.89,neck);" \
"irradiance*=1.-.16*socket*below-.14*skin*below*smoothstep(87.,133.,y);" \
"float energy=.046+.069*nose+.036*cheek+.111*lip;" \
"float scatter=.035*pow(shine,10.)+energy*pow(shine,58.);" \
"float fresnel=edge*edge;" \
"float brush=clamp(1.+2.45*grain,.43,1.55);" \
"vec3 gloss=vec3(.94,.887,.84)*scatter*brush*tissue*min(1.,1.26*c.g);" \
"vec3 lit=albedo*c.rgb*abs(expression.w)*irradiance+gloss;" \
"lit+=rim*(.126+.56*fresnel)*mix(.55,1.,flesh)*(1.-neck*.88);" \
"lit+=vec3(.045,.068,.106)*pow(upLight,19.)*brush*flesh;" \
"if(rainCourt>.5){" \
"float pool=max(0.,dot(q,vec3(.24,-.87,.42)));" \
"vec3 reflected=vec3(.119,.229,.326)*(upLight*upLight+.45*pool);" \
"lit+=albedo*(.095+.063*socket+reflected)+vec3(.63,.81,1.)*scatter*tissue;" \
"}" \
"lit*=mix(1.,.65+.35*c.g,neck);" \
"lit=mix(lit,albedo*c.rgb*vec3(1.17,1.086,1.097)*abs(expression.w),.69*inner);" \
"lit+=vec3(.025,.018,.011)*cheek*(1.-below);" \
"if(expression.w<0.){" \
"float bounce=smoothstep(-.42,.84,incidence)*(.54+.46*turn);" \
"lit*=vec3(.804,.82,.92)+bounce*vec3(.306,.224,.091);" \
"lit+=tissue*cheek*vec3(.053,.009,.002)*(1.-below);" \
"lit+=vec3(.049,.051,.061)*socket*turn*(1.-blink);" \
"lit+=rim*vec3(.14,.10,.12)*tissue;" \
"}" \
"if(expression.w==1.){" \
"float keyLight=smoothstep(-.38,.92,dot(q,vec3(-.697,.36,.62)));" \
"float halfLight=1.-smoothstep(.06,.84,abs(q.z));" \
"vec3 bounce=vec3(.079,.118,.172)*halfLight*max(0.,q.x);" \
"lit*=vec3(.826,.843,.911)+keyLight*vec3(.225,.205,.151);" \
"lit+=bounce+vec3(.129,.085,.058)*halfLight*max(0.,-q.x);" \
"lit+=vec3(.026,.012,.008)*cheek*(1.-below)+vec3(.040,.038,.036)*socket*turn*(1.-blink);" \
"float temple=skin*smoothstep(49.,82.,x)*(1.-smoothstep(38.,89.,y));" \
"lit*=1.-.17*temple-.085*skin*smoothstep(80.,115.,y);" \
"lit+=vec3(.030,.022,.019)*tissue*cheek*soft*(1.-key);" \
"lit+=vec3(.031,.019,.014)*tissue*lip*shine*shine;" \
"}" \
"if(expression.w==1.||expression.w<0.){" \
"float split=smoothstep(-.41,.79,incidence);" \
"float jaw=skin*smoothstep(79.,124.,y);" \
"lit*=mix(vec3(.764,.816,.92),vec3(1.109,1.047,1.006),split)*(1.-.18*jaw);" \
"lit+=vec3(.062,.024,.014)*cheek*(1.-edge)*split+rim*(.084+.14*edge);" \
"lit*=1.-vec3(.039,.142,.123)*lip;" \
"lit+=vec3(.056,.042,.029)*lip*shine*shine*smoothstep(1.,5.,y-landmarks.z);" \
"}" \
"c.rgb=lit;" \
"}" \
"c.rgb/=1.+max(vec3(0.),c.rgb-.738)*1.08;c.a=1.;" \
"}}"
