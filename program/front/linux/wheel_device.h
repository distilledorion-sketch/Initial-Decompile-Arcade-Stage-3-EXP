// Linux: the wheel itself, through SDL. The part of class Wheel that differs from Windows; wheel.h includes it inside the class.
  HWND win;std::string file;SDL_Joystick*d=nullptr;SDL_Haptic*motor=nullptr;int fx[4]={-1,-1,-1,-1};bool forces=false;int again=0;
  struct Axis{int n=-1;double rest=32767,full=65535;};std::map<std::string,Axis>axes;std::map<std::string,int>buttons;
  LONG raw(int n)const{return n<0||!d||n>=SDL_JoystickNumAxes(d)?32767:SDL_JoystickGetAxis(d,n)+32768;}
  bool button(int n)const{return d&&n<SDL_JoystickNumButtons(d)&&SDL_JoystickGetButton(d,n);}
  int pov()const{if(!d||SDL_JoystickNumHats(d)<1)return-1;switch(SDL_JoystickGetHat(d,0)){case SDL_HAT_UP:return 0;case SDL_HAT_RIGHTUP:return 4500;case SDL_HAT_RIGHT:return 9000;case SDL_HAT_RIGHTDOWN:return 13500;case SDL_HAT_DOWN:return 18000;case SDL_HAT_LEFTDOWN:return 22500;case SDL_HAT_LEFT:return 27000;case SDL_HAT_LEFTUP:return 31500;}return-1;}
  bool read(){if(d&&!SDL_JoystickGetAttached(d))shut();if(!d){if(--again<0){again=120;open();}return false;}return true;}
  void shut(){if(motor){SDL_HapticClose(motor);motor=nullptr;}for(int&k:fx)k=-1;if(d){SDL_JoystickClose(d);d=nullptr;}forces=false;}
  void open(){
    int best=-1;for(int i=0;i<SDL_NumJoysticks();i++){const bool wheel=SDL_JoystickGetDeviceType(i)==SDL_JOYSTICK_TYPE_WHEEL;if(wheel){best=i;real=true;break;}if(best<0&&!SDL_IsGameController(i))best=i;}
    if(best<0||!(d=SDL_JoystickOpen(best)))return;const char*n=SDL_JoystickName(d);name=n?n:"wheel";
    if((motor=SDL_HapticOpenFromJoystick(d))){const unsigned can=SDL_HapticQuery(motor);forces=can&(SDL_HAPTIC_CONSTANT|SDL_HAPTIC_DAMPER|SDL_HAPTIC_SPRING|SDL_HAPTIC_SINE);if(can&SDL_HAPTIC_AUTOCENTER)SDL_HapticSetAutocenter(motor,0);if(can&SDL_HAPTIC_GAIN)SDL_HapticSetGain(motor,100);}}
  void run(int k,SDL_HapticEffect&e){if(!motor||!(SDL_HapticQuery(motor)&e.type))return;if(fx[k]<0)fx[k]=SDL_HapticNewEffect(motor,&e);else SDL_HapticUpdateEffect(motor,fx[k],&e);if(fx[k]>=0)SDL_HapticRunEffect(motor,fx[k],1);}
public:
  void hold(bool on){if(!motor||!forces)return;if(SDL_HapticQuery(motor)&SDL_HAPTIC_PAUSE){if(on)SDL_HapticPause(motor);else SDL_HapticUnpause(motor);}else if(on)SDL_HapticStopAll(motor);}
  void force(int k,float a,float b,unsigned ms){
    if(!forces)return;auto lim=[this](double x){return(Sint16)std::clamp(x*32767*scale,-32767.0,32767.0);};SDL_HapticEffect e{};SDL_HapticDirection straight{};straight.type=SDL_HAPTIC_STEERING_AXIS;
    if(k==0){e.type=SDL_HAPTIC_CONSTANT;e.constant.direction=straight;e.constant.length=SDL_HAPTIC_INFINITY;e.constant.level=turned?-lim(a):lim(a);run(0,e);}
    else if(k==1||k==2){e.type=k==1?SDL_HAPTIC_DAMPER:SDL_HAPTIC_SPRING;auto&c=e.condition;c.direction=straight;c.length=SDL_HAPTIC_INFINITY;c.left_coeff[0]=c.right_coeff[0]=lim(b);c.left_sat[0]=c.right_sat[0]=(Uint16)(std::abs((int)lim(a))*2);run(k,e);}
    else if(k==3){e.type=SDL_HAPTIC_SINE;auto&p=e.periodic;p.direction=straight;p.length=std::max(ms,1u);p.period=(Uint16)std::clamp(b>0?1000/b:1000.f,1.f,32767.f);p.magnitude=(Sint16)std::abs((int)lim(a));run(3,e);}
    else if(motor)SDL_HapticStopAll(motor);}
  ~Wheel(){shut();}
private:
