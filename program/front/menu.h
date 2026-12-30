#pragma once
// The F1 menu: a bar at the top with panels that drop down (Dear ImGui). It only changes `conf` and notes down what is to be done; main.cpp does it after the picture is drawn (`changed`, `order`).
#include <functional>
#ifdef _WIN32
#include <io.h>
#endif
#include <algorithm>
#include "settings.h"
#include "lobby.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_dx11.h"
inline void line(HDC h,RECT r,const std::string&t,int size,COLORREF c,UINT how=DT_LEFT,int weight=500){HFONT f=CreateFontA(-size,0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,"Segoe UI");auto o=SelectObject(h,f);SetBkMode(h,TRANSPARENT);SetTextColor(h,c);DrawTextA(h,t.c_str(),-1,&r,how|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX|DT_END_ELLIPSIS);SelectObject(h,o);DeleteObject(f);}
class Menu{
  int unfolding=0;std::vector<std::pair<ImGuiKey,bool>>early; // keys wait here until the bar is open, and between two of them until a panel has changed
  int opened=0;bool ready=false,buttons=false,desk=false,armed=false;int height=0,preset=2;float u=1;std::string waitFor,note;bool waitPad=false;ULONGLONG waitEnd=0;std::vector<std::pair<bool,std::string>>todo;std::vector<int>before;bool settling=true;
  void did(const std::string&k){todo.push_back({true,k});}void ask(const std::string&w){todo.push_back({false,w});}
  void tip(const char*t){if(t&&*t&&ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip|ImGuiHoveredFlags_DelayNone|ImGuiHoveredFlags_NoNavOverride)){ImGui::BeginTooltip();ImGui::PushTextWrapPos(u*26);ImGui::TextUnformatted(t);ImGui::PopTextWrapPos();ImGui::EndTooltip();}}
  void check(const char*l,const char*k,const char*t=""){bool b=conf[k];if(ImGui::Checkbox(l,&b)){conf.set(k,b);did(k);}tip(t);}
  void slide(const char*l,const char*k,int lo,int hi,const char*f,const char*t=""){int v=conf[k];ImGui::TextUnformatted(l);ImGui::PushID(k);ImGui::SetNextItemWidth(u*15);if(ImGui::SliderInt("##s",&v,lo,hi,f,ImGuiSliderFlags_AlwaysClamp)){conf.put(k,v);did(k);}if(ImGui::IsItemDeactivatedAfterEdit())conf.save();tip(t);ImGui::PopID();}
  void combo(const char*l,const char*k,const std::vector<std::pair<int,const char*>>&c,const char*t=""){ImGui::TextUnformatted(l);const char*now="?";for(auto&x:c)if(x.first==conf[k])now=x.second;ImGui::PushID(k);ImGui::SetNextItemWidth(u*15);if(ImGui::BeginCombo("##c",now)){for(auto&x:c)if(ImGui::Selectable(x.second,x.first==conf[k])){conf.set(k,x.first);did(k);}ImGui::EndCombo();}else tip(t);ImGui::PopID();}
  bool wide(const char*l,const char*t=""){bool b=ImGui::Button(l,{u*15,0});tip(t);return b;}
  void bind(int code){ // the key's or button's old job takes the one that becomes free
    int old=conf[waitFor];if(code>=0)for(auto&a:actions()){std::string k=(waitPad?"pad_":"key_")+std::string(a.name);if(k!=waitFor&&conf[k]==code){conf.set(k,old);note=std::string("\"")+a.text+"\" is now on "+(waitPad?padName(old):keyName(old))+".";}}
    conf.set(waitFor,waitPad&&code<0?-1:code<0?0:code);waitFor.clear();settling=true;}
  void cell(const Action&a,bool pad){std::string k=(pad?"pad_":"key_")+std::string(a.name);bool w=waitFor==k;std::string t=(w?pad?"press a button...":"press a key...":pad?padName(conf[k]):keyName(conf[k]))+"##"+k;
    if(w)ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(.75f,.45f,.1f,1));if(ImGui::Button(t.c_str(),{-1,0})&&waitFor.empty()){waitFor=k;waitPad=pad;waitEnd=GetTickCount64()+8000;armed=false;note.clear();}if(w)ImGui::PopStyleColor();}
  void buttonWindow(){
    ImGui::SetNextWindowPos({u*2,u*2.4f},ImGuiCond_Appearing);ImGui::SetNextWindowSize({u*34,0},ImGuiCond_Appearing);ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,ImVec2(u*.4f,u*.08f));ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,ImVec2(u*.5f,u*.3f));
    if(ImGui::Begin("Controller Configuration",&buttons,ImGuiWindowFlags_NoCollapse)){
      if(ImGui::BeginTable("t",3,ImGuiTableFlags_RowBg|ImGuiTableFlags_BordersInnerV|ImGuiTableFlags_SizingStretchProp)){ImGui::TableSetupColumn("Cabinet",0,1.1f);ImGui::TableSetupColumn("Keyboard",0,1);ImGui::TableSetupColumn("Pad",0,1.1f);ImGui::TableHeadersRow();
        for(auto&a:actions()){ImGui::TableNextRow();ImGui::TableNextColumn();ImGui::AlignTextToFramePadding();ImGui::TextUnformatted(a.text);ImGui::TableNextColumn();cell(a,false);ImGui::TableNextColumn();cell(a,true);}ImGui::EndTable();}
      ImGui::TextDisabled("%s",waitFor.empty()?note.empty()?"Click one, then press the new key or button.":note.c_str():"Esc: leave as it was    Del: none");
      if(ImGui::Button("Reset Keyboard")){conf.reset("key_");note="Done.";}ImGui::SameLine();if(ImGui::Button("Reset Pad")){conf.reset("pad_");note="Done.";}
      ImGui::SeparatorText("Try it");double s=0,g=0,b=0;if(tryOut)tryOut(s,g,b);auto bar=[&](const char*l,double v){ImGui::ProgressBar((float)v,{-u*7,0},"");ImGui::SameLine();ImGui::TextUnformatted(l);};bar("Steering",(s+1)/2);bar("Accelerator",g);bar("Brake",b);}
    ImGui::End();ImGui::PopStyleVar(2);}
  void deskWindow(){
    ImGui::SetNextWindowPos({ImGui::GetIO().DisplaySize.x-u*2,u*2.4f},ImGuiCond_Appearing,{1,0});
    if(ImGui::Begin("Buttons of the Developers' Menu",&desk,ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_AlwaysAutoResize)){
      if(ImGui::BeginTable("d",3,ImGuiTableFlags_RowBg|ImGuiTableFlags_SizingFixedFit)){for(auto h:{"Sega's panel","Keyboard","Pad"})ImGui::TableSetupColumn(h);ImGui::TableHeadersRow();
        static const char*const r[][3]={{"1P stick","Arrow keys","D-pad"},{"1P START (open)","Enter","Start"},{"1P SHOT 1 2 3 4","A S D F","A B X Y"},{"2P stick","I K J L","Right stick"},{"2P START (leave a screen)","Backspace","Back"},{"2P SHOT 1 2 3 4","Q W E R","LB RB, stick clicks"},{"Wheel, pedals","Steering keys","Stick, triggers"}};
        for(auto&x:r){ImGui::TableNextRow();for(auto c:x){ImGui::TableNextColumn();ImGui::TextUnformatted(c);}}ImGui::EndTable();}}
    ImGui::End();}
  // Two cabinets linked by a cable, only that the cable is a network
  char address[64]{},code[16]{};int game=0;bool any=true;
  void multiplayer(){
    auto text=[&](const std::string&t){ImGui::PushTextWrapPos(ImGui::GetCursorPosX()+u*17);ImGui::TextUnformatted(t.c_str());ImGui::PopTextWrapPos();};
    if(linked){text("This cabinet is linked to another one.");text(linkText?linkText():"");if(wide("Unplug the Cable","Restarts the game as a single cabinet."))ask("unplug");return;}
    auto v=lobby.view();if(!v.line.empty()){text(v.line);if(!v.code.empty()){ImGui::SetWindowFontScale(2);ImGui::TextUnformatted(v.code.c_str());ImGui::SetWindowFontScale(1);if(ImGui::Button("Copy"))ImGui::SetClipboardText(v.code.c_str());}}
    for(size_t i=0;i<v.games.size();i++){ImGui::PushID((int)i);if(wide(("Join Stage "+std::to_string(v.games[i].stage)+" at "+v.games[i].address).c_str())){lobby.joinLan(v.games[i].address);ImGui::PopID();return;}ImGui::PopID();}
    if(v.busy){if(wide("Cancel"))lobby.cancel();text("You can close this menu and play on meanwhile. As soon as somebody is there, both games start again as two linked cabinets.");return;}
    if(!v.line.empty()&&!v.busy&&wide("OK"))lobby.cancel();
    if(!game)game=stage;static const char*const names[]={"Arcade Stage 1","Arcade Stage 2","Arcade Stage 3"};int k=game-1;ImGui::TextUnformatted("Game");ImGui::SetNextItemWidth(u*15);if(ImGui::Combo("##game",&k,names,3))game=k+1;tip("Whoever waits decides. The one who joins gets the same game.");
    ImGui::SeparatorText("This Network (LAN)");if(wide("Wait for a Player","The other PC then finds this one. If Windows asks, allow the game in private networks."))lobby.waitLan(game);if(wide("Find Games"))lobby.searchLan();
    ImGui::SetNextItemWidth(u*10);const bool go=ImGui::InputTextWithHint("##address","Address",address,sizeof address,ImGuiInputTextFlags_EnterReturnsTrue);tip("If the game is not found by itself: the other PC's address, as 192.168.0.5");ImGui::SameLine();if(ImGui::Button("Join##address",{-1,0})||go)lobby.joinLan(address);
    ImGui::SeparatorText("Steam (Spacewar)");if(wide("Get a Code","For playing with a friend anywhere. Steam has to run on both PCs, and shows that you play Spacewar."))lobby.waitCode(game);
    ImGui::SetNextItemWidth(u*10);const bool go2=ImGui::InputTextWithHint("##code","Code",code,sizeof code,ImGuiInputTextFlags_EnterReturnsTrue|ImGuiInputTextFlags_CharsUppercase|ImGuiInputTextFlags_CharsNoBlank);ImGui::SameLine();if(ImGui::Button("Join##code",{-1,0})||go2)lobby.joinCode(code);
    if(wide("Random Opponent","Anybody who looks for one at the same time with this program."))lobby.random(game,any);ImGui::Checkbox("Any Stage",&any);tip("Off: only somebody who chose the same stage.");}
  // One word in the bar. Walking along it with keys or a pad drops the panels down, as a mouse does
  std::string at;bool head(const char*l,bool first=false){
    bool o=ImGui::BeginMenu(l);if(o){at=l;return true;}auto&g=*ImGui::GetCurrentContext();
    if(opened>1)return false; // the bar itself has to settle first
    if(first&&opened){ImGui::SetFocusID(ImGui::GetItemID(),ImGui::GetCurrentWindow());g.NavCursorVisible=g.NavHighlightItemUnderNav=true;at=l;}
    else if(ImGui::IsItemFocused()&&g.NavCursorVisible&&at!=l){at=l;ImGui::OpenPopup(l);}
    return false;}
  void bar(){
    if(!ImGui::BeginMainMenuBar())return;
    if(head("SH-4AGE",true)){
      if(ImGui::MenuItem(inGame?"Back to the Game":"Close this Menu","F1"))ask("close");bool full=conf["fullscreen"];if(ImGui::MenuItem("Full Screen","F11",&full)){conf.set("fullscreen",full);did("fullscreen");}ImGui::Separator();
      if(ImGui::BeginMenu(inGame?"Change Game":"Start Game")){for(int i=1;i<4;i++)if(ImGui::MenuItem(("Arcade Stage "+std::to_string(i)).c_str(),nullptr,inGame&&i==stage))ask("game"+std::to_string(i));ImGui::EndMenu();}
      if(inGame){if(ImGui::MenuItem("Restart the Game"))ask("restart");if(ImGui::MenuItem("Start Screen","Esc"))ask("start");}ImGui::Separator();if(ImGui::MenuItem("Quit"))ask("quit");ImGui::EndMenu();}
    if(head("Settings")){
      if(ImGui::BeginMenu("Audio")){slide("Volume","volume",0,100,"%d %%","100 % is the board's own level.");check("Silent in the Background","quiet");ImGui::EndMenu();}
      if(ImGui::BeginMenu("Graphics")){
        combo("Resolution","resolution",{{0,"Same as the window"},{480,"480 lines (cabinet)"},{720,"720 lines"},{960,"960 lines"},{1080,"1080 lines"},{1440,"1440 lines"},{1920,"1920 lines"},{2880,"2880 lines"}},"How finely the game is drawn. More lines than your screen has cost a lot and show little.");
        combo("Frame Rate","rate",{{0,"Same as the screen"},{60,"60 (cabinet, no interpolation)"},{75,"75"},{90,"90"},{120,"120"},{144,"144"},{165,"165"},{240,"240"},{360,"360"},{480,"480"},{1000,"1000"},{9999,"Unlimited"}},"Interpolation: the game itself always runs at Sega's speed, and the pictures in between are worked out. More than your screen shows only costs power.");
        combo("Keep It Smooth","smooth",{{1,"On"},{0,"Off"}},"On: if the graphics card cannot keep up with the frame rate, the game is drawn less finely until you change the resolution or start again.");
        combo("Transparency","transparency",{{2,"Exact"},{1,"Fast"},{0,"Fastest"}},"Smoke, glass, leaves and lights. Exact is Sega's picture. The faster ones can draw them in the wrong order, but need far less of the graphics card.");combo("Scaling","sharp",{{0,"Smooth"},{1,"Hard pixels"}});combo("V-Sync","vsync",{{0,"Automatic"},{1,"On"},{2,"Off"}},"Automatic: no torn pictures and hardly any delay. On: as well, and never more pictures than the screen shows. Off: least delay, pictures can tear.");check("Show Pictures per Second","fps");ImGui::EndMenu();}
      if(ImGui::BeginMenu("General")){check("Pause while this Menu is Open","menupause");check("Pause in the Background","pause");ImGui::EndMenu();}
      ImGui::Separator();if(wide("Reset All Settings","Also the keys and pad buttons.")){conf.reset();did("*");}ImGui::EndMenu();}
    if(head("Controls")){
      if(wide("Controller Configuration","Choose keys and pad buttons."))buttons=true;ImGui::Separator();
      slide("Keyboard Steering Speed","turn",1,10,"%d","How fast the wheel turns while a steering key is held. 5 is usual.");slide("Pad Dead Zone","deadzone",0,40,"%d %%","How far the stick moves before the car steers.");ImGui::Separator();
      ImGui::Text("Wheel: %s",wheelName?wheelName().c_str():"");if(wide("Set Up the Wheel","Asks for the wheel, the pedals and the buttons one after the other. Esc stops."))ask("wheel");
      slide("Wheel Force","force",0,100,"%d %%","How strongly the game may pull and shake a real wheel.");check("Turn the Force Round","reverse","For wheels that push the wrong way.");ImGui::EndMenu();}
    if(head("Enhancements")){
      static const char*const names[]={"Slow PC","Cabinet","Default","Finest Picture"};ImGui::TextUnformatted("Presets");ImGui::SetNextItemWidth(u*15);ImGui::Combo("##p",&preset,names,4);
      if(ImGui::Button("Apply Preset")){static const int v[4][6]={{720,0,1,0,0,60},{480,2,1,0,0,60},{0,2,1,0,0,0},{2880,2,16,0,0,0}};int i=0;for(auto k:{"resolution","transparency","filtering","sharp","shape","rate"})conf.put(k,v[preset][i++]);if(preset<2){conf.put("smooth",1);conf.put("upscale",1);conf.put("packs",0);conf.put("view",0);conf.put("fov",100);}conf.save();did("resolution");}tip("Changes the picture settings only.");ImGui::Separator();
      if(ImGui::BeginMenu("Gameplay")){check("Start-Up Animation","intro","Shows the SH-4AGE logo before a stage begins. Any key or button skips it.");check("Free Play","freeplay","Starts without coins. Works after a restart.");check("Skip the Start-Up","skip","Hurries through the board's own start, about 25 seconds.");ImGui::EndMenu();}
      if(ImGui::BeginMenu("Graphics")){combo("Picture Shape","shape",{{0,"4:3 (cabinet)"},{1,"16:9, sees more"},{3,"21:9, sees most"},{2,"Stretched"}},"The wide ones are not Sega's picture: things can appear or vanish at the edges.");slide("Field of View","fov",80,140,"%d %%","How much the race camera sees. 100 % is Sega's picture, more shows more and feels faster.");combo("View Distance","view",{{0,"Cabinet"},{1,"Far"},{2,"Farther"},{3,"Whole course"}},"Draws more of the course ahead and behind. You will rarely see a change: Sega already draws nearly all that hills and trees do not hide. Trees follow from the next race on.");combo("Texture Sharpness","filtering",{{1,"Cabinet"},{2,"2x"},{4,"4x"},{8,"8x"},{16,"16x"}},"Makes the road sharper in the distance.");combo("Texture Upscaling","upscale",{{1,"Off"},{2,"2x"},{4,"4x"}},"Smooths blocky textures (xBRZ). Good for signs and writing, trees can look painted.");ImGui::Separator();check("Use Texture Packs","packs","Pictures from the folder textures/Stage 1, 2 or 3 replace the game's own.");check("Save the Game's Textures","savetex","Writes every texture that is shown to textures/saved, to make a pack from. The game can stutter meanwhile. Off again at the next start.");ImGui::EndMenu();}
      ImGui::EndMenu();}
    if(head("Multiplayer")){multiplayer();ImGui::EndMenu();}
    if(head("Developer Tools")){
      if(!inGame)ImGui::TextDisabled("Choose these on the start screen");
      else{if(wide("Sega's Test Menu","The operator's menu, as with the test button in the cabinet."))ask("test");
        if(wide(makers?"Back to the Normal Game":"Developers' Menu",makers?"Restarts the game.":"USER SEQUENCE, the menu Sega's makers used. Restarts the game."))ask("dev");}
      if(wide("Buttons of that Menu"))desk=true;ImGui::EndMenu();}
    ImGui::EndMainMenuBar();}
public:
  Lobby lobby;bool linked=false;std::function<std::string()>linkText;
  bool shown=false,inGame=false,makers=false;int stage=1;std::function<void(const std::string&)>changed,order;std::function<std::string()>wheelName;std::function<void(double&,double&,double&)>tryOut;
  void show(bool game){shown=true;inGame=game;opened=3;unfolding=8;early.clear();settling=true;waitFor.clear();note.clear();}
  void hide(){shown=false;waitFor.clear();if(ready){ImGui::GetIO().ClearInputKeys();ImGui::GetIO().ClearInputMouse();ImGui::ClosePopupsOverWindow(nullptr,false);}}
  void settle(){settling=true;} // a button still held from before does not count
  bool waiting()const{return!waitFor.empty();}
  // The next key while a new one is asked for
  void capture(int k){if(k==VK_ESCAPE)waitFor.clear();else if(k==VK_DELETE)bind(-1);else if(!waitPad&&k!=VK_F1&&k!=VK_F11&&k!=VK_LWIN&&k!=VK_RWIN){note.clear();bind(k);}}
  bool nothingOpen()const{return!ready||(ImGui::GetCurrentContext()->OpenPopupStack.empty()&&!buttons&&!desk);}
  bool closeWindow(){if(!ready||!ImGui::GetCurrentContext()->OpenPopupStack.empty()||(!buttons&&!desk))return false;buttons=desk=false;return true;}
  // codes: everything pressed on the pad at this moment
  void pad(const std::vector<int>&codes){
    if(!ready)return;auto&io=ImGui::GetIO();if(settling){if(codes.empty())settling=false;else return;}
    if(waiting()){if(GetTickCount64()>waitEnd)waitFor.clear();else if(waitPad){if(codes.empty())armed=true;else if(armed){note.clear();bind(codes[0]);}}return;}
    static const std::pair<int,ImGuiKey>map[]={{0,ImGuiKey_GamepadDpadUp},{1,ImGuiKey_GamepadDpadDown},{2,ImGuiKey_GamepadDpadLeft},{3,ImGuiKey_GamepadDpadRight},{21,ImGuiKey_GamepadDpadUp},{20,ImGuiKey_GamepadDpadDown},{18,ImGuiKey_GamepadDpadLeft},{19,ImGuiKey_GamepadDpadRight},{12,ImGuiKey_GamepadFaceDown},{13,ImGuiKey_GamepadFaceRight}};
    auto has=[](const std::vector<int>&v,int c){return std::count(v.begin(),v.end(),c)>0;};if(has(codes,7)&&!has(before,7))ask("close");if(has(codes,13)&&!has(before,13)&&!closeWindow()&&nothingOpen())ask("close");
    for(auto&m:map)if(has(codes,m.first)!=has(before,m.first))io.AddKeyEvent(m.second,has(codes,m.first));before=codes;}
  // Windows' mouse and keyboard. True: used up
  bool input(UINT m,WPARAM w,LPARAM l,HWND h){
    if(!ready)return false;auto&io=ImGui::GetIO();
    switch(m){
      case WM_MOUSEMOVE:{POINT p{(short)LOWORD(l),(short)HIWORD(l)};io.AddMousePosEvent((float)p.x,(float)p.y);return true;}
      case WM_LBUTTONDOWN:case WM_LBUTTONDBLCLK:io.AddMousePosEvent((float)(short)LOWORD(l),(float)(short)HIWORD(l));io.AddMouseButtonEvent(0,true);SetCapture(h);return true;case WM_LBUTTONUP:io.AddMouseButtonEvent(0,false);ReleaseCapture();return true;
      case WM_MOUSEWHEEL:io.AddMouseWheelEvent(0,GET_WHEEL_DELTA_WPARAM(w)/(float)WHEEL_DELTA);return true;case WM_KILLFOCUS:early.clear();io.ClearInputKeys();return false;
      case WM_KEYDOWN:case WM_KEYUP:{static const std::pair<int,ImGuiKey>map[]={{VK_UP,ImGuiKey_UpArrow},{VK_DOWN,ImGuiKey_DownArrow},{VK_LEFT,ImGuiKey_LeftArrow},{VK_RIGHT,ImGuiKey_RightArrow},{VK_RETURN,ImGuiKey_Enter},{VK_SPACE,ImGuiKey_Space},{VK_ESCAPE,ImGuiKey_Escape},{VK_TAB,ImGuiKey_Tab},{VK_PRIOR,ImGuiKey_PageUp},{VK_NEXT,ImGuiKey_PageDown},{VK_HOME,ImGuiKey_Home},{VK_END,ImGuiKey_End}};
        for(auto&x:map)if(x.first==(int)w){early.push_back({x.second,m==WM_KEYDOWN});}if(w==VK_CONTROL)io.AddKeyEvent(ImGuiMod_Ctrl,m==WM_KEYDOWN);if(io.WantTextInput){if(w==VK_BACK)io.AddKeyEvent(ImGuiKey_Backspace,m==WM_KEYDOWN);if(w==VK_DELETE)io.AddKeyEvent(ImGuiKey_Delete,m==WM_KEYDOWN);for(char c:{'A','C','V','X'})if((char)w==c)io.AddKeyEvent(ImGuiKey(ImGuiKey_A+c-'A'),m==WM_KEYDOWN);}return true;}
      case WM_CHAR:if(w>=32)io.AddInputCharacterUTF16((ImWchar16)w);return true;}
    return false;}
  bool typing()const{return ready&&ImGui::GetIO().WantTextInput;}
  void prepare(ID3D11Device*dev,ID3D11DeviceContext*ctx){ // before the first key can come
    if(!ready){IMGUI_CHECKVERSION();ImGui::CreateContext();auto&io=ImGui::GetIO();io.IniFilename=nullptr;io.ConfigFlags|=ImGuiConfigFlags_NavEnableKeyboard|ImGuiConfigFlags_NavEnableGamepad;ImGui_ImplDX11_Init(dev,ctx);io.BackendFlags|=ImGuiBackendFlags_HasGamepad;ready=true;}}
  void draw(HWND,ID3D11Device*dev,ID3D11DeviceContext*ctx,int W,int H){
    prepare(dev,ctx);
    auto&io=ImGui::GetIO();
    if(H!=height){height=H;float s=std::clamp(H/34.f,12.f,60.f);u=s;static bool font=false;
#ifdef _WIN32
      char w[MAX_PATH];GetWindowsDirectoryA(w,MAX_PATH);const std::string f=std::string(w)+"/Fonts/consola.ttf";
#else
      const std::string f=idasFont;
#endif
      if(!font&&(access(f.c_str(),4)||!io.Fonts->AddFontFromFileTTF(f.c_str())))io.Fonts->AddFontDefault();font=true;
      auto&y=ImGui::GetStyle();y=ImGuiStyle();ImGui::StyleColorsDark();y.ScaleAllSizes(s/14);y.FontSizeBase=s;y.WindowRounding=y.PopupRounding=y.FrameRounding=0;y.FramePadding={s*.4f,s*.3f};y.ItemSpacing={s*.5f,s*.45f};y.WindowPadding={s*.5f,s*.5f};y.HoverDelayShort=0;
      auto c=y.Colors;c[ImGuiCol_MenuBarBg]={.1f,.1f,.1f,1};c[ImGuiCol_PopupBg]=c[ImGuiCol_WindowBg]={.06f,.065f,.075f,.97f};c[ImGuiCol_FrameBg]={.14f,.23f,.36f,1};c[ImGuiCol_Button]={.17f,.3f,.46f,1};c[ImGuiCol_Header]={.2f,.38f,.6f,1};c[ImGuiCol_HeaderHovered]=c[ImGuiCol_HeaderActive]={.23f,.48f,.8f,1};c[ImGuiCol_Border]={.35f,.37f,.42f,.8f};}
    ImGui_ImplDX11_NewFrame();{static ULONGLONG was=GetTickCount64();auto t=GetTickCount64();io.DeltaTime=std::max<ULONGLONG>(1,t-was)/1000.f;was=t;}io.DisplaySize={(float)W,(float)H};ImGui::NewFrame();bar();if(buttons)buttonWindow();if(desk)deskWindow();if(opened)opened--;if(unfolding)unfolding--;else if(!early.empty()){io.AddKeyEvent(early[0].first,early[0].second);unfolding=early[0].second?1:3;early.erase(early.begin());}ImGui::Render();ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());}
  // What was clicked: true: a setting has changed, false: something is to be done
  std::vector<std::pair<bool,std::string>>take(){auto t=std::move(todo);todo.clear();return t;}
};
