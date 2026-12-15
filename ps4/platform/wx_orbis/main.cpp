#include <SDL2/SDL.h>
#include <algorithm>
#include <cstdio>
#include <string>
#include "local_file_manager.h"

namespace {
FILE* gLog = nullptr;
LocalFileManager gFiles;
std::size_t gScroll = 0;
enum class UiMode { Browser, Menu, Keyboard, ConfirmDelete };
enum class KeyboardAction { CreateFolder, Rename };
UiMode gMode = UiMode::Browser;
KeyboardAction gKeyboardAction = KeyboardAction::CreateFolder;
int gMenuSelection = 0, gKeyboardRow = 0, gKeyboardColumn = 0;
std::string gInputText, gClipboardPath;
bool gClipboardMove = false;
std::string gStatus = "FILE MANAGER READY";
SDL_GameController* gController = nullptr;
const char* gMenuItems[] = {"NEW FOLDER", "RENAME", "DELETE", "COPY", "CUT", "PASTE", "CANCEL"};
const char* gKeyboardRows[] = {"QWERTYUIOP", "ASDFGHJKL_", "ZXCVBNM012", "3456789.- "};

void Log(const char* message) {
    std::puts(message);
    if (gLog) { std::fprintf(gLog, "%s\n", message); std::fflush(gLog); }
}

void Fatal(const char* stage) {
    const char* error = SDL_GetError();
    std::fprintf(stdout, "[FileZilla] FATAL: %s: %s\n", stage, error);
    if (gLog) { std::fprintf(gLog, "[FileZilla] FATAL: %s: %s\n", stage, error); std::fflush(gLog); }
    for (;;) SDL_Delay(1000);
}

const char* Glyph(char c) {
    switch (c) {
    case 'A': return "01110""10001""10001""11111""10001""10001""10001";
    case 'B': return "11110""10001""10001""11110""10001""10001""11110";
    case 'C': return "01111""10000""10000""10000""10000""10000""01111";
    case 'D': return "11110""10001""10001""10001""10001""10001""11110";
    case 'E': return "11111""10000""10000""11110""10000""10000""11111";
    case 'F': return "11111""10000""10000""11110""10000""10000""10000";
    case 'G': return "01111""10000""10000""10111""10001""10001""01111";
    case 'H': return "10001""10001""10001""11111""10001""10001""10001";
    case 'I': return "11111""00100""00100""00100""00100""00100""11111";
    case 'J': return "00111""00010""00010""00010""10010""10010""01100";
    case 'K': return "10001""10010""10100""11000""10100""10010""10001";
    case 'L': return "10000""10000""10000""10000""10000""10000""11111";
    case 'M': return "10001""11011""10101""10101""10001""10001""10001";
    case 'N': return "10001""11001""10101""10011""10001""10001""10001";
    case 'O': return "01110""10001""10001""10001""10001""10001""01110";
    case 'P': return "11110""10001""10001""11110""10000""10000""10000";
    case 'Q': return "01110""10001""10001""10001""10101""10010""01101";
    case 'R': return "11110""10001""10001""11110""10100""10010""10001";
    case 'S': return "01111""10000""10000""01110""00001""00001""11110";
    case 'T': return "11111""00100""00100""00100""00100""00100""00100";
    case 'U': return "10001""10001""10001""10001""10001""10001""01110";
    case 'V': return "10001""10001""10001""10001""10001""01010""00100";
    case 'W': return "10001""10001""10001""10101""10101""10101""01010";
    case 'X': return "10001""10001""01010""00100""01010""10001""10001";
    case 'Y': return "10001""10001""01010""00100""00100""00100""00100";
    case 'Z': return "11111""00001""00010""00100""01000""10000""11111";
    case '0': return "01110""10001""10011""10101""11001""10001""01110";
    case '1': return "00100""01100""00100""00100""00100""00100""01110";
    case '2': return "01110""10001""00001""00010""00100""01000""11111";
    case '3': return "11110""00001""00001""01110""00001""00001""11110";
    case '4': return "00010""00110""01010""10010""11111""00010""00010";
    case '5': return "11111""10000""10000""11110""00001""00001""11110";
    case '6': return "01110""10000""10000""11110""10001""10001""01110";
    case '7': return "11111""00001""00010""00100""01000""01000""01000";
    case '8': return "01110""10001""10001""01110""10001""10001""01110";
    case '9': return "01110""10001""10001""01111""00001""00001""01110";
    case '/': return "00001""00010""00010""00100""01000""01000""10000";
    case '.': return "00000""00000""00000""00000""00000""00110""00110";
    case '-': return "00000""00000""00000""11111""00000""00000""00000";
    case ':': return "00000""00110""00110""00000""00110""00110""00000";
    case '_': return "00000""00000""00000""00000""00000""00000""11111";
    case ' ': return "00000""00000""00000""00000""00000""00000""00000";
    default: return "00000""00000""00000""00000""00000""00000""00000";
    }
}

void Text(SDL_Renderer* r, int x, int y, const std::string& s, SDL_Color color, int scale=2) {
    SDL_SetRenderDrawColor(r, color.r, color.g, color.b, color.a);
    for (char raw : s) {
        char c = raw >= 'a' && raw <= 'z' ? static_cast<char>(raw - 32) : raw;
        const char* bits = Glyph(c);
        for (int row=0; row<7; ++row)
            for (int col=0; col<5; ++col)
                if (bits[row*5+col] == '1') {
                    SDL_Rect p{x + col*scale, y + row*scale, scale, scale};
                    SDL_RenderFillRect(r, &p);
                }
        x += 6*scale;
    }
}

void Fill(SDL_Renderer* r, SDL_Rect rect, SDL_Color color) {
    SDL_SetRenderDrawColor(r, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(r, &rect);
}

std::string SizeText(std::uint64_t n) {
    if (n >= 1024ULL*1024ULL*1024ULL) return std::to_string(n/(1024ULL*1024ULL*1024ULL))+" GB";
    if (n >= 1024ULL*1024ULL) return std::to_string(n/(1024ULL*1024ULL))+" MB";
    if (n >= 1024ULL) return std::to_string(n/1024ULL)+" KB";
    return std::to_string(n)+" B";
}

void OpenKeyboard(KeyboardAction action) {
    gKeyboardAction = action; gInputText.clear();
    if (action == KeyboardAction::Rename && !gFiles.Empty()) gInputText = gFiles.Entries()[gFiles.Selection()].name;
    gKeyboardRow = 0; gKeyboardColumn = 0; gMode = UiMode::Keyboard;
}
void FinishKeyboard() {
    bool ok = gKeyboardAction == KeyboardAction::CreateFolder ? gFiles.CreateDirectory(gInputText) : gFiles.RenameSelected(gInputText);
    gStatus = ok ? "OPERATION COMPLETE" : gFiles.Error(); gMode = UiMode::Browser; gScroll = 0;
}
void RunMenuAction() {
    switch (gMenuSelection) {
    case 0: OpenKeyboard(KeyboardAction::CreateFolder); break;
    case 1: if (gFiles.Empty()) gStatus = "SELECT AN ITEM FIRST"; else OpenKeyboard(KeyboardAction::Rename); break;
    case 2: if (gFiles.Empty()) gStatus = "SELECT AN ITEM FIRST"; else gMode = UiMode::ConfirmDelete; break;
    case 3: case 4:
        if (gFiles.Empty()) gStatus = "SELECT AN ITEM FIRST";
        else { gClipboardPath = gFiles.SelectedPath(); gClipboardMove = gMenuSelection == 4; gStatus = "CLIPBOARD READY"; gMode = UiMode::Browser; }
        break;
    case 5:
        if (gClipboardPath.empty()) gStatus = "CLIPBOARD IS EMPTY";
        else { bool ok = gFiles.TransferPathTo(gClipboardPath, gFiles.Path(), gClipboardMove); gStatus = ok ? "TRANSFER COMPLETE" : gFiles.Error(); if (ok && gClipboardMove) gClipboardPath.clear(); }
        gMode = UiMode::Browser; break;
    default: gMode = UiMode::Browser; break;
    }
}
void HandleConfirm(bool yes) {
    if (yes) { bool ok = gFiles.DeleteSelected(); gStatus = ok ? "DELETE COMPLETE" : gFiles.Error(); gScroll = 0; }
    else gStatus = "DELETE CANCELLED";
    gMode = UiMode::Browser;
}
void HandleGameController(SDL_GameControllerButton b) {
    if (gMode == UiMode::Browser) {
        if (b == SDL_CONTROLLER_BUTTON_DPAD_UP) gFiles.MoveSelection(-1);
        else if (b == SDL_CONTROLLER_BUTTON_DPAD_DOWN) gFiles.MoveSelection(1);
        else if (b == SDL_CONTROLLER_BUTTON_A) gFiles.EnterSelected();
        else if (b == SDL_CONTROLLER_BUTTON_B) gFiles.GoParent();
        else if (b == SDL_CONTROLLER_BUTTON_X) { gFiles.Refresh(); gStatus = "DIRECTORY REFRESHED"; }
        else if (b == SDL_CONTROLLER_BUTTON_Y || b == SDL_CONTROLLER_BUTTON_START) { gMenuSelection = 0; gMode = UiMode::Menu; }
    } else if (gMode == UiMode::Menu) {
        if (b == SDL_CONTROLLER_BUTTON_DPAD_UP) gMenuSelection = (gMenuSelection + 6) % 7;
        else if (b == SDL_CONTROLLER_BUTTON_DPAD_DOWN) gMenuSelection = (gMenuSelection + 1) % 7;
        else if (b == SDL_CONTROLLER_BUTTON_A) RunMenuAction();
        else if (b == SDL_CONTROLLER_BUTTON_B) gMode = UiMode::Browser;
    } else if (gMode == UiMode::ConfirmDelete) {
        if (b == SDL_CONTROLLER_BUTTON_A) HandleConfirm(true);
        else if (b == SDL_CONTROLLER_BUTTON_B) HandleConfirm(false);
    } else if (gMode == UiMode::Keyboard) {
        if (b == SDL_CONTROLLER_BUTTON_DPAD_UP) gKeyboardRow = (gKeyboardRow + 3) % 4;
        else if (b == SDL_CONTROLLER_BUTTON_DPAD_DOWN) gKeyboardRow = (gKeyboardRow + 1) % 4;
        else if (b == SDL_CONTROLLER_BUTTON_DPAD_LEFT) gKeyboardColumn = (gKeyboardColumn + 9) % 10;
        else if (b == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) gKeyboardColumn = (gKeyboardColumn + 1) % 10;
        else if (b == SDL_CONTROLLER_BUTTON_A) gInputText.push_back(gKeyboardRows[gKeyboardRow][gKeyboardColumn]);
        else if (b == SDL_CONTROLLER_BUTTON_X && !gInputText.empty()) gInputText.pop_back();
        else if (b == SDL_CONTROLLER_BUTTON_START) FinishKeyboard();
        else if (b == SDL_CONTROLLER_BUTTON_B) gMode = UiMode::Browser;
    }
}
void DrawModal(SDL_Renderer* r) {
    SDL_Color white{245,247,249,255}, muted{170,181,190,255}, panel{43,51,60,255}, selected{35,105,155,255};
    if (gMode == UiMode::Browser) return;
    Fill(r,{510,170,900,700},panel);
    if (gMode == UiMode::Menu) {
        Text(r,550,195,"FILE OPERATIONS",white,3);
        for (int i=0;i<7;++i) { int y=260+i*68; if (i==gMenuSelection) Fill(r,{540,y-10,820,52},selected); Text(r,570,y,gMenuItems[i],white,3); }
        Text(r,550,760,"UP DOWN SELECT   CROSS OK   CIRCLE BACK",muted,2);
    } else if (gMode == UiMode::ConfirmDelete) {
        Text(r,550,205,"CONFIRM DELETE?",white,3); Text(r,550,350,"CROSS: DELETE",muted,2); Text(r,550,410,"CIRCLE: CANCEL",muted,2);
    } else {
        Text(r,550,195,gKeyboardAction==KeyboardAction::CreateFolder ? "CREATE FOLDER" : "RENAME ITEM",white,3);
        Fill(r,{550,255,820,66},{25,31,37,255}); Text(r,570,280,gInputText.empty() ? "_" : gInputText,white,3);
        for (int row=0;row<4;++row) for (int col=0;col<10;++col) { int x=550+col*82,y=355+row*72; if(row==gKeyboardRow && col==gKeyboardColumn) Fill(r,{x,y,72,56},selected); std::string k(1,gKeyboardRows[row][col]==' ' ? '_' : gKeyboardRows[row][col]); Text(r,x+20,y+18,k,white,2); }
        Text(r,550,660,"CROSS TYPE   SQUARE BACKSPACE",muted,2); Text(r,550,710,"OPTIONS SAVE   CIRCLE CANCEL",muted,2);
    }
}

void Draw(SDL_Renderer* r) {
    const SDL_Color bg{25,29,34,255}, panel{35,41,48,255}, header{48,58,68,255};
    const SDL_Color white{235,239,242,255}, muted{155,168,178,255};
    const SDL_Color blue{35,105,155,255}, green{93,176,111,255};
    Fill(r,{0,0,1920,1080},bg);
    Fill(r,{0,0,1920,76},header);
    Text(r,34,25,"FILEZILLA",white,4);
    Text(r,390,31,"PS4 FILE MANAGER",muted,2);

    const int top=110, paneH=800, leftX=28, paneW=920, rightX=972;
    Fill(r,{leftX,top,paneW,paneH},panel);
    Fill(r,{rightX,top,paneW,paneH},panel);
    Fill(r,{leftX,top,paneW,54},header);
    Fill(r,{rightX,top,paneW,54},header);
    Text(r,leftX+22,top+18,"LOCAL SITE",green,2);
    Text(r,rightX+22,top+18,"REMOTE SITE",muted,2);
    Text(r,leftX+22,top+78,"PATH:",muted,2);
    std::string path=gFiles.Path();
    if(path.size()>68) path="..."+path.substr(path.size()-65);
    Text(r,leftX+120,top+78,path,white,2);
    Fill(r,{leftX+16,top+112,paneW-32,2},header);
    Text(r,leftX+22,top+130,"NAME",muted,2);
    Text(r,leftX+690,top+130,"SIZE",muted,2);
    Fill(r,{leftX+16,top+156,paneW-32,2},header);

    const int rowY=top+174, rowH=34, visible=17;
    if(gFiles.Selection()<gScroll) gScroll=gFiles.Selection();
    if(gFiles.Selection()>=gScroll+visible) gScroll=gFiles.Selection()-visible+1;
    const auto& entries=gFiles.Entries();
    for(std::size_t i=gScroll;i<entries.size() && i<gScroll+visible;++i) {
        int y=rowY+static_cast<int>(i-gScroll)*rowH;
        if(i==gFiles.Selection()) Fill(r,{leftX+12,y-5,paneW-24,rowH},blue);
        const auto& e=entries[i];
        Text(r,leftX+24,y,e.directory?"[D] "+e.name:e.name,white,2);
        if(!e.directory) Text(r,leftX+690,y,SizeText(e.size),muted,2);
    }
    if(entries.empty()) Text(r,leftX+24,rowY,"EMPTY DIRECTORY",muted,2);
    if(!gFiles.Error().empty()) Text(r,leftX+24,rowY+40,gFiles.Error(),SDL_Color{230,130,110,255},2);

    Text(r,rightX+28,top+100,"NOT CONNECTED",white,3);
    Text(r,rightX+28,top+170,"REMOTE BROWSER WILL APPEAR",muted,2);
    Text(r,rightX+28,top+205,"AFTER FTP CONNECTION SUPPORT",muted,2);
    Text(r,rightX+28,top+270,"LOCAL BROWSING IS ACTIVE",green,2);

    Fill(r,{28,930,1864,112},header);
    Text(r,52,950,"CROSS OPEN   CIRCLE PARENT   TRIANGLE FILE OPERATIONS",white,2);
    Text(r,52,990,"UP DOWN SELECT   SQUARE REFRESH",muted,2);
    std::string status=gStatus;
    if(status.size()>100) status=status.substr(0,100);
    Text(r,970,990,status,green,2);
    DrawModal(r);
    SDL_RenderPresent(r);
}

void Navigate(int delta) { gFiles.MoveSelection(delta); }
void HandleButton(Uint8 button) {
    if(button==0) { gFiles.EnterSelected(); }
    else if(button==1) { gFiles.GoParent(); }
    else if(button==2) { gFiles.Refresh(); }
}
}

int main(int, char**) {
    setvbuf(stdout,nullptr,_IONBF,0);
    gLog=std::fopen("/data/FileZilla.log","a");
    Log("[FileZilla] SDL2 local file manager starting");
    if(SDL_Init(SDL_INIT_VIDEO)!=0) Fatal("SDL video initialization");
    if(SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER)==0) {
        SDL_GameControllerEventState(SDL_ENABLE);
        if(SDL_NumJoysticks()>0 && SDL_IsGameController(0)) {
            gController=SDL_GameControllerOpen(0);
            if(gController) Log("[FileZilla] game controller connected");
            else Log("[FileZilla] game controller open failed");
        } else Log("[FileZilla] no mapped game controller detected");
    }
    if(!gController && SDL_InitSubSystem(SDL_INIT_JOYSTICK)==0) {
        SDL_JoystickEventState(SDL_ENABLE);
        if(SDL_NumJoysticks()>0) {
            SDL_Joystick* pad=SDL_JoystickOpen(0);
            if(pad) Log("[FileZilla] raw joystick connected");
            else Log("[FileZilla] raw joystick open failed");
        } else Log("[FileZilla] no joystick detected");
    }
    SDL_Window* window=SDL_CreateWindow("FileZilla",SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,1920,1080,0);
    if(!window) Fatal("SDL_CreateWindow");
    SDL_Renderer* renderer=SDL_CreateRenderer(window,-1,0);
    if(!renderer) Fatal("SDL_CreateRenderer");
    SDL_StartTextInput();
    Log("[FileZilla] local file manager initialized");
    for(;;) {
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            if(event.type==SDL_KEYDOWN) {
                const SDL_Keycode key=event.key.keysym.sym;
                if(key==SDLK_UP) Navigate(-1);
                else if(key==SDLK_DOWN) Navigate(1);
                else if(gMode==UiMode::Keyboard && key==SDLK_LEFT) gKeyboardColumn=(gKeyboardColumn+9)%10;
                else if(gMode==UiMode::Keyboard && key==SDLK_RIGHT) gKeyboardColumn=(gKeyboardColumn+1)%10;
                else if(gMode==UiMode::Keyboard && key==SDLK_RETURN) FinishKeyboard();
                else if(gMode==UiMode::Keyboard && key==SDLK_BACKSPACE && !gInputText.empty()) gInputText.pop_back();
                else if(key==SDLK_ESCAPE) { if(gMode==UiMode::ConfirmDelete) HandleConfirm(false); else gMode=UiMode::Browser; }
                else if(key==SDLK_RETURN && gMode==UiMode::Browser) gFiles.EnterSelected();
                else if(key==SDLK_BACKSPACE && gMode==UiMode::Browser) gFiles.GoParent();
                else if(key==SDLK_r && gMode==UiMode::Browser) { gFiles.Refresh(); gStatus="DIRECTORY REFRESHED"; }
                else if(key==SDLK_t && gMode==UiMode::Browser) { gMenuSelection=0; gMode=UiMode::Menu; }
            } else if(event.type==SDL_TEXTINPUT && gMode==UiMode::Keyboard) {
                gInputText += event.text.text;
            } else if(event.type==SDL_JOYHATMOTION) {
                if(event.jhat.value & SDL_HAT_UP) Navigate(-1);
                else if(event.jhat.value & SDL_HAT_DOWN) Navigate(1);
                else if(event.jhat.value & SDL_HAT_LEFT && gMode==UiMode::Keyboard) gKeyboardColumn=(gKeyboardColumn+9)%10;
                else if(event.jhat.value & SDL_HAT_RIGHT && gMode==UiMode::Keyboard) gKeyboardColumn=(gKeyboardColumn+1)%10;
            } else if(event.type==SDL_JOYBUTTONDOWN) HandleButton(event.jbutton.button);
            else if(event.type==SDL_CONTROLLERBUTTONDOWN) HandleGameController(static_cast<SDL_GameControllerButton>(event.cbutton.button));
        }
        Draw(renderer);
        SDL_Delay(16);
    }
}
