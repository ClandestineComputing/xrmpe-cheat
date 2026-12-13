#include <windows.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdbool.h>
#include <d3d9.h>
#include <d3dx9.h>
#pragma comment(lib, "d3d9.lib")
#pragma comment(lib, "d3dx9.lib")
#include "stuff.h"
#include "config.h"
#include "sizes.h"
#include "offsets.h"

uint32_t jmpBackHash;
uint64_t hash = 0;
uint64_t hashTwo = 0;
#define newHash 3665637825
uint64_t newHashTwo = 0;
void __declspec(naked) hashFunction() {

    _asm {
    
        push ebx

        mov ebx, dword ptr [esi + 0x38]
        mov dword ptr hash, ebx

        mov ebx, dword ptr [esi + 0x3C]
        mov dword ptr hashTwo, ebx

        pop ebx

    }

	printf("original hash = %" PRIu64 "\n", hash);
	printf("original hash2 = %" PRIu64 "\n", hashTwo);

    _asm {

        mov dword ptr [esi + 0x38], newHash //first hash
        mov dword ptr [esi + 0x3C],  0 //second hash?
        mov eax, dword ptr [esi + 0x38]
        mov edx, dword ptr [esi + 0x3C]

    }
    _asm {

        jmp [jmpBackHash]

    }

}



uint32_t jmpBackName;
char name[64];
char* newName = name;
bool executed = false;
void __declspec(naked) nameFunction() {


    _asm {
        push eax
    }

    if (executed) {
        _asm {
			pop eax
            mov eax, newName
			push eax
			lea ecx, [esp+0x0C]
			jmp [jmpBackName]
        }
    } else {
		_asm {
		
			pop eax
			push eax
			lea ecx, [esp+0x0C]
			jmp [jmpBackName]

		}
    }

}

uint32_t jmpBackDestroy;
uintptr_t deletedAddress;

char* playerName;
uint32_t jmpBackEntityUpdate;
uintptr_t entityPtr = NULL;
uintptr_t entityList[4096];
uint32_t entityCounter = 0;
void __declspec(naked) entityUpdateFunction() {

    _asm {

        push eax
        push esp
        push esi

        mov eax, [esp + 0x08]
        mov entityPtr, eax

    }

	if (NULL != entityPtr) printf("%x\n", entityPtr);
    playerName = entityPtr + 8;
    if (0 == strncmp(" ROTCA_O\\", playerName, 9)) {
        entityList[entityCounter] = entityPtr;
        ++entityCounter;
    };

    _asm {

        pop esi
        pop esp
        pop eax
        lea ecx, [esi + 0x40014]
        jmp [jmpBackEntityUpdate]

    }

}

void __declspec(naked) destroyFunction() {

    _asm {

        push ebp
        mov deletedAddress, ebp

    }

    if (0 == strncmp(" ROTCA_O\\", deletedAddress + 8, 9)) {
        printf("DELETED PLAYER %s\n", (char*)(deletedAddress + 0x30C));
        for (int i = 0; i < entityCounter; ++i) {
            if (deletedAddress == entityList[i]) entityList[i] = NULL;
        }
    }

    _asm {

        pop ebp
        movzx eax, word ptr[ebp + 0x000000A4]
        jmp[jmpBackDestroy]

    }

}

uint32_t jmpBackDeath;
uintptr_t deadPlayerAddress;
void __declspec(naked) deathFunction() {

    _asm {

        mov ebp, [eax + ecx * 0x4 + 0x4C]
        mov deadPlayerAddress, ebp

    }

    if (0 == strncmp(" ROTCA_O\\", deadPlayerAddress + 8, 9)) {
        printf("Player %s has passed away!\n", (char*)(deadPlayerAddress + 0x30C));
        for (int i = 0; i < entityCounter; ++i) {
            if (deadPlayerAddress == entityList[i]) entityList[i] = NULL;
        }
    }

    _asm {

        test ebp, ebp
        jmp[jmpBackDeath]

    }

}

uint32_t jmpBackKill;
uint16_t playerToKillID = 0;
bool killingPlayer = false;
void __declspec(naked) killFunction() {

    if (killingPlayer) {
        printf("Killing player with ID %x\n", playerToKillID);
        _asm {
            movzx eax, playerToKillID;
			jmp[jmpBackKill]
        }
    } else {
        _asm {
            movzx eax, word ptr[esi + 0x000000A4]
			jmp[jmpBackKill]
        }
    }
}

//todo fix recoil on first shot
uint32_t jmpBackRecoil;
void __declspec(naked) noRecoilFunction() {

    _asm {

        xorps xmm1, xmm0
        movss [esp], xmm1
        jmp [jmpBackRecoil]

    }

}

void* playerPositionStruct = NULL;
uint32_t jmpBackPlayerPosition;
void __declspec(naked) playerPositionFunction() {

    _asm {

        mov playerPositionStruct, eax
        fld dword ptr[eax + 0x4]
        fstp dword ptr[ebx + 0x4]
        jmp [jmpBackPlayerPosition]

    }

}

void* demoRecordStruct = NULL;
uint32_t jmpBackDemoCords;
void __declspec(naked) demoCordsFunction() {

    _asm {

        mov demoRecordStruct, esi
        movss dword ptr [esi + 0x34], xmm1
        jmp [jmpBackDemoCords]

    }

}

uint32_t jmpBackStamina;
void __declspec(naked) staminaFunction() {

    _asm {

        mov eax, 1
        cvtsi2ss xmm0, eax
        movss[esi + 0x114], xmm0
        jmp [jmpBackStamina]

    }

}

uint32_t jmpBackJumpStamina;
void __declspec(naked) jumpStaminaFunction() {

    _asm {

        mov eax, 1
        cvtsi2ss xmm0, eax
        movss [esi + 276], xmm0

        jmp [jmpBackJumpStamina]

    }

}

uint32_t jmpBackWeight;
_declspec(naked) weightFunction() {

    _asm {

        push eax
        mov eax, 0
        cvtsi2ss xmm0, eax
        pop eax
        jmp [jmpBackWeight]

    }

}

uint32_t jmpBackSpeed;
_declspec(naked) speedFunction() {

    _asm {

        mov eax, 14
        cvtsi2ss xmm0, eax
        jmp [jmpBackSpeed]

    }

}

void (*Kill)(void);
uint32_t jmpBackCommand;
char* command;
bool liquidate = false;
uint32_t liquidationID;
_declspec(naked) commandFunction() {

    _asm {

        mov [ebp-0x0C], ecx
        lea ecx, [edi+0x01]
        mov command, edi
        push esi
        push eax
        push esp
        push ecx 
        push edx 
        push ebp 
        push edi
        push ebx

    }

    if ('/' == command[0]) {

        char* commandArgument = strtok(command, " ");
        if (0 == strncmp("/name", commandArgument, 5)) {

            executed = true;
            commandArgument = strtok(NULL, " ");
            strncpy(name, commandArgument, sizeof(name));

        } else if (0 == strncmp("/kill", commandArgument, 5)) {
        
            commandArgument = strtok(NULL, " ");
            liquidationID = atoi(commandArgument);
            if (NULL != entityList[liquidationID]) {

                liquidate = true;

            }


        }


    }

    _asm {
        
        pop ebx
        pop edi
        pop ebp
        pop edx
        pop ecx
        pop esp
        pop eax
        pop esi
        jmp [jmpBackCommand]

    }

}

//Define "demo_record 1" function
typedef void(__stdcall* _demoRecordFunction)(char* a);
_demoRecordFunction demoRecordFunction;

bool (__stdcall* DeviceIoControlPtr)(HANDLE, DWORD, LPVOID, DWORD, LPVOID, DWORD, LPDWORD, LPOVERLAPPED);

bool __stdcall myDeviceIoControlHook(
    HANDLE hDevice, 
    DWORD dwIoControlCode,
    LPVOID lpInBuffer,
    DWORD nInBufferSize,
    LPVOID lpOutBuffer,
    DWORD nOutBufferSize,
    LPDWORD lpBytesReturned,
    LPOVERLAPPED lpOverlapped) {

   bool returnValue = (*DeviceIoControlPtr)(hDevice, dwIoControlCode, lpInBuffer, nInBufferSize, lpOutBuffer, nOutBufferSize, lpBytesReturned, lpOverlapped);

    if (IOCTL_STORAGE_QUERY_PROPERTY == dwIoControlCode) {

        STORAGE_DEVICE_DESCRIPTOR* deviceDescriptor = lpOutBuffer;
        uint32_t  serialNumberOffset = deviceDescriptor->SerialNumberOffset;

        if (0 != serialNumberOffset) {

            char newSerial[] = "wd-JMPse288tZg";
            memset((uint32_t)lpOutBuffer + serialNumberOffset, 0x5A, 15);
            strncpy_s((uint32_t)lpOutBuffer + serialNumberOffset, 15, newSerial, 15);
            char* serialNumber = (uint32_t)lpOutBuffer + serialNumberOffset;
            printf("serial number = %s\n", serialNumber);

        }

    }

    return returnValue;

}

intptr_t xrEngine;
intptr_t xrRender;
D3DMATRIX viewMatrix;
D3DMATRIX projectionMatrix;
intptr_t screenWidth;
intptr_t screenHeight;

bool worldToScreen(D3DXVECTOR3 world, D3DXVECTOR2* screen) {

    screenWidth = *(int32_t*)(xrEngine + 0x99BE4);
    screenHeight = *(int32_t*)(xrEngine + 0x99BE8);

    memcpy(&viewMatrix, xrEngine + 0x99C40, sizeof(viewMatrix));
    memcpy(&projectionMatrix, xrEngine + 0x99C80, sizeof(projectionMatrix));

    D3DXMATRIX viewProjectionMatrix;
    D3DXMatrixMultiply(&viewProjectionMatrix, &viewMatrix, &projectionMatrix);

    D3DXVECTOR4 clipSpacePosition;
    D3DXVec3Transform(&clipSpacePosition, &world, &viewProjectionMatrix);

    if (0.0F >= clipSpacePosition.w) return false;

    float invW = 1.0f / clipSpacePosition.w;
    clipSpacePosition.x *= invW;
    clipSpacePosition.y *= invW;
    clipSpacePosition.z *= invW;

    D3DXVECTOR2 screenPosition;
    screen->x = (clipSpacePosition.x * 0.5f + 0.5f) * screenWidth;
    screen->y = (1.0f - (clipSpacePosition.y * 0.5f + 0.5f)) * screenHeight;

    return true;

}

void drawLine(int x1, int y1, int x2, int y2, int thickness, D3DCOLOR color, IDirect3DDevice9* device) {

    ID3DXLine* line;
    D3DXCreateLine(device, &line);
    
    D3DXVECTOR2 lineVector[2];
    lineVector[0].x = x1;
    lineVector[0].y = y1;
    lineVector[1].x = x2;
    lineVector[1].y = y2;
    line->lpVtbl->SetWidth(line, thickness);
    line->lpVtbl->Draw(line, lineVector, 2, color);
    line->lpVtbl->Release(line);

}

ID3DXFont* font = NULL;
void drawText(const char* text, float x, float y, D3DCOLOR color, IDirect3DDevice9* device) {

    if (NULL == font) D3DXCreateFont(device, 16, 0, FW_NORMAL, 1, false, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Times New Roman", &font);
    RECT rect;
    SetRect(&rect, x + 1, y + 1, x + 1, y + 1);
    font->lpVtbl->DrawTextA(font, NULL, text, -1, &rect, DT_CENTER | DT_NOCLIP, D3DCOLOR_ARGB(255, 0, 0, 0));

    SetRect(&rect, x, y, x, y);
    font->lpVtbl->DrawTextA(font, NULL, text, -1, &rect, DT_CENTER | DT_NOCLIP, color);


}

intptr_t localPlayer;
bool esp = false;
HRESULT (__stdcall* endScenePtr)(IDirect3DDevice9*);
HRESULT __stdcall myEndScene(IDirect3DDevice9* device) {

    if (true == esp) {

		D3DXVECTOR3 worldPosition = {0.0F, 0.0F, 0.0F};
		D3DXVECTOR2 screenPosition;

		for (int i = 0; i < entityCounter; ++i) {

			if (NULL == entityList[i]) continue;
			if (*(int32_t*)localPlayer == entityList[i]) continue;

			worldPosition.x = *(float*)(entityList[i] + 0xEC);
			worldPosition.y = *(float*)(entityList[i] + 0xF0);
			worldPosition.z = *(float*)(entityList[i] + 0xF4);

			if (worldToScreen(worldPosition, &screenPosition)) {
				//drawLine(screenPosition.x, screenPosition.y, 2560 / 2, 1440, 2, D3DCOLOR_ARGB(255, 0, 255, 0), device);
				drawText((char*)entityList[i] + 0x30C, screenPosition.x, screenPosition.y, D3DCOLOR_ARGB(255, 255, 255, 255), device);
			}

		}

    }

    return (*endScenePtr)(device);

}

void** vTable;
void hookEndScene() {

    IDirect3D9* D3D9 = Direct3DCreate9(D3D_SDK_VERSION);
    if (NULL == D3D9) return;
    D3DPRESENT_PARAMETERS d3dpp;
    ZeroMemory(&d3dpp, sizeof(d3dpp));
    d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    d3dpp.hDeviceWindow = GetForegroundWindow();
    d3dpp.Windowed = true;
    IDirect3DDevice9* device = NULL;
    D3D9->lpVtbl->CreateDevice(D3D9, D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, d3dpp.hDeviceWindow, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &d3dpp, &device);

    vTable = *(void***)(device);
    endScenePtr = trampolineHook(vTable[42], myEndScene, 7);
    device->lpVtbl->Release(device);
    D3D9->lpVtbl->Release(D3D9);

}

int(__cdecl* loadBufferPtr)(int*, const char*, size_t, const char*);
int myLoadBuffer(int* L, const char* buffer, size_t bufferSize, const char* name) {

    printf("\nname = %s\n", name);

    if (dumpScript && NULL != strstr(name, script2dump)) {

        FILE* script;
        char scriptPath[1024];
        sprintf(scriptPath, "scripts\\%s", script2dump);
        script = fopen(scriptPath, "a"); //rb to read; a to append
        fprintf(script, "%s", buffer);
        printf("file dumped\n");
        fclose(script);

    }

    if (NULL != strstr(name, "bind_stalker.script")) {

        FILE* neededScript;
        neededScript = fopen("scripts\\mybind_stalker.script", "rb"); //rb to read; a to append

        if (NULL == neededScript) {

            printf("Failed to find script\n");
            return (*loadBufferPtr)(L, buffer, bufferSize, name);

        }

        fseek(neededScript, 0, SEEK_END);
        uint32_t fileSize = ftell(neededScript);
        fseek(neededScript, 0, SEEK_SET);

        char* newBuffer = malloc(fileSize + 1);
        if (NULL == newBuffer) return (*loadBufferPtr)(L, buffer, bufferSize, name);
        fread(newBuffer, fileSize, 1, neededScript);
        fclose(neededScript);

        newBuffer[fileSize] = 0;

        printf("Script modified!\n");
        return (*loadBufferPtr)(L, newBuffer, fileSize, name);

    }

    return (*loadBufferPtr)(L, buffer, bufferSize, name);

}

int (__cdecl* loadBuffer)(int*, const char*, size_t, const char*);
int (__cdecl* pcallPtr)(int*, int, int, int);
void (__cdecl* Msg)(const char*, ...);

int myPcall(int* L, int nargs, int nresults, int errFunc) {

    return (*pcallPtr)(L, nargs, nresults, errFunc);

}

void initialize(HINSTANCE instance) {

    AllocConsole();
    SetConsoleOutputCP(1251); //Чтобы тупорылые новиопские буквы не были кубиками
    SetConsoleTitleW(L"Боровские Освободительные Инструменты");
    FILE* file;
    freopen_s(&file, "CONOUT$", "wb", stdout);

    printf("Initialized!\n");
    printf("\nInsert - Infinite Stamina.\n"
        "Home - Super Speed.\n"
        "Del - +200K.\n"
        "PgUp - Infinite weight.\n"
        "PgDown - Lower the gravity.\n"
        "Pause - No recoil.\n"
        "ScrollLock - Spectator mode (rshift 2 teleport)\n\n");

    intptr_t xrGame = GetModuleHandle(L"xrGame.dll");
    xrEngine = GetModuleHandle(L"xrEngine.exe");
    intptr_t xrPhysics = GetModuleHandle(L"xrPhysics.dll");
    intptr_t xrLua = GetModuleHandle(L"xrLua.dll");
    intptr_t xrCore = GetModuleHandle(L"xrCore.dll");
    intptr_t kernel32 = GetModuleHandle(L"KERNEL32.dll");
    intptr_t ode = GetModuleHandle(L"ode.dll");
    intptr_t lua = GetModuleHandle(L"lua.JIT.1.1.4.dll");
    intptr_t directx = GetModuleHandle(L"d3d9.dll");
	xrRender = GetModuleHandle(L"xrRender_R2.dll");

    //functions
    demoRecordFunction = (_demoRecordFunction)(xrGame + demoRecordOffset);
    loadBuffer = (intptr_t)GetProcAddress(lua, "luaL_loadbuffer");
    Msg = (intptr_t)(xrCore + 0x28C70);
    Kill = (intptr_t)(xrGame + 0x242350);

    //detours
    //stamina thing
    intptr_t staminaAddress = xrGame + 0x27F76F;
    jmpBackStamina = staminaAddress + staminaSize;
    int32_t staminaBytes[staminaSize] = { 0 };
    memcpy(staminaBytes, staminaAddress, staminaSize);
    bool staminaHooked = false;

    intptr_t jumpStaminaAddress = xrGame + 0xF93AC;
    jmpBackJumpStamina = jumpStaminaAddress + staminaSize;

    //weight thing
    intptr_t weightAddress = xrGame + 0x339474;
    jmpBackWeight = weightAddress + weightSize;
    int32_t weightBytes[weightSize] = { 0 };
    memcpy(weightBytes, weightAddress, weightSize);
    bool weightHooked = false;

    //speed thing
    intptr_t speedAddress = xrPhysics + 0x4910;
    jmpBackSpeed = speedAddress + speedSize;
    int32_t speedBytes[speedSize] = { 0 };
    memcpy(speedBytes, speedAddress, speedSize);
    bool speedHooked = false;

    //spectator thing
    intptr_t spectatorAddress = xrGame + 0x23A18C;
    int32_t spectatorBytes[spectatorSize] = { 0 };
    memcpy(spectatorBytes, spectatorAddress, spectatorSize);
    jnz2jmp(spectatorAddress);
    bool spectatorHooked = true;

    //demo record camera cords
    intptr_t demoCordsAddress = xrEngine + 0x41FB7;
    jmpBackDemoCords = demoCordsAddress + demoCordsSize;
    int32_t demoCordsBytes[demoCordsSize] = { 0 };
    memcpy(demoCordsBytes, demoCordsAddress, demoCordsSize);
    hook(demoCordsAddress, demoCordsFunction, demoCordsSize);

    //player position thing
    intptr_t playerPositionAddress = xrPhysics + 0x259E2;
    jmpBackPlayerPosition = playerPositionAddress + playerPositionSize;
    int32_t playerPositionBytes[playerPositionSize] = { 0 };
    memcpy(playerPositionBytes, playerPositionAddress, playerPositionSize);
    hook(playerPositionAddress, playerPositionFunction, playerPositionSize);

    //recoil thing
    intptr_t recoilAddress = xrGame + 0x2738B1;
    jmpBackRecoil = recoilAddress + recoilSize;
    int32_t recoilBytes[recoilSize] = { 0 };
    memcpy(recoilBytes, recoilAddress, recoilSize);
    bool recoilHooked = false;

    //hash thing
    intptr_t hashAddress = xrCore + 0x279C5;
    jmpBackHash = hashAddress + hashSize;
    int32_t hashBytes[hashSize] = { 0 };
    memcpy(hashBytes, hashAddress, hashSize);
	//hook(hashAddress, hashFunction, hashSize);

    //entity list thing
    intptr_t entityListAddress = xrEngine + 0x6892C;
    jmpBackEntityUpdate = entityListAddress + entityListSize;
    int32_t entityListBytes[entityListSize] = { 0 };
    memcpy(entityListBytes, entityListAddress, entityListSize);
    hook(entityListAddress, entityUpdateFunction, entityListSize);

    //destroy function thing
    intptr_t destroyAddress = xrEngine + 0x68707;
    jmpBackDestroy = destroyAddress + destroySize;
    int32_t destroyBytes[destroySize] = { 0 };
    memcpy(destroyBytes, destroyAddress, destroySize);
    hook(destroyAddress, destroyFunction, destroySize);

    //death function thing
    intptr_t deathAddress = xrGame + 0x27e23c;
    jmpBackDeath = deathAddress + deathSize;
    int32_t deathBytes[deathSize] = { 0 };
    memcpy(deathBytes, deathAddress, deathSize);
    hook(deathAddress, deathFunction, deathSize);

    //kill function thing
    intptr_t killAddress = xrGame + 0x2423F8;
    jmpBackKill = killAddress + killSize;
    int32_t killBytes[killSize] = { 0 };
    memcpy(killBytes, killAddress, killSize);
    hook(killAddress, killFunction, killSize);

    //name thing
    intptr_t nameAddress = xrGame + 0x2bd6d1;
    jmpBackName = nameAddress + nameSize;
    int32_t nameBytes[nameSize] = { 0 };
    memcpy(nameBytes, nameAddress, nameSize);
	hook(nameAddress, nameFunction, nameSize);

    //console commands thing
    intptr_t commandAddress = xrEngine + 0x620EF;
    jmpBackCommand = commandAddress + commandSize;
    int32_t commandBytes[commandSize] = { 0 };
    memcpy(commandBytes, commandAddress, commandSize);
    hook(commandAddress, commandFunction, commandSize);

    //trampoline hooks
    //intptr_t DeviceIoControlAddress = GetProcAddress(kernel32, "DeviceIoControl");
    //DeviceIoControlPtr = trampolineHook(DeviceIoControlAddress, myDeviceIoControlHook, unbanSize);

    intptr_t loadBufferAddress = GetProcAddress(lua, "luaL_loadbuffer");
    loadBufferPtr = trampolineHook(loadBufferAddress, myLoadBuffer, 6);

    int32_t endSceneBytes[7] = { 0 };
	memcpy(endSceneBytes, directx + 0x64060, 7);
	hookEndScene(); 

    //hooks

    //game variables
    //money
    int32_t moneyOffset[4] = { 0x18, 0x50, 0x160, 0x24 };
    intptr_t player = xrEngine + 0x000992D4;
    localPlayer = xrGame + 0x6ECC04;

    //gravity
    const float originalGravity = -19.620001;
    float* gravity = (float*)(ode + 0x31114); //+-4
    bool gravityChanged = false;

    //Main loop
    while (!GetAsyncKeyState(VK_END)) {

        //no recoil hack
        if (GetAsyncKeyState(VK_PAUSE)) {

            if (!recoilHooked) {

                hook(recoilAddress, noRecoilFunction, recoilSize);
                recoilHooked = true;
                printf("[Z] Сжатый воздух активирован!\n");
                (*Msg)("- [Z] Сжатый воздух активирован!\n");

            }
            else if (recoilHooked) {

                unhook(recoilBytes, recoilAddress, recoilSize);
                recoilHooked = false;
                printf("[Z] Сжатый воздух деактивирован!\n");
                (*Msg)("! [Z] Сжатый воздух деактивирован!\n");

            }
        }

        //spectator hack
        if (GetAsyncKeyState(VK_SCROLL)) {

            demoRecordFunction(0x0);
            printf("Бачим....\n");
            (*Msg)("Бачим...\n");

        }

        //infinite weight
        if (GetAsyncKeyState(VK_PRIOR)) {

            if (!weightHooked) {

                hook(weightAddress, weightFunction, weightSize);
                weightHooked = true;
                printf("[Z] Бесконечный вес активирован!\n");
                (*Msg)("- [Z] Бесконечный вес активирован!\n");

            }
            else if (weightHooked) {

                unhook(weightBytes, weightAddress, weightSize);
                weightHooked = false;
                printf("[Z] Бесконечный вес деактивирован!!\n");
                (*Msg)("! [Z] Бесконечный вес деактивирован!!\n");

            }

        }

        //infinite stamina
        if (GetAsyncKeyState(VK_INSERT) & 0x8000) {

            if (!staminaHooked) {

                hook(staminaAddress, staminaFunction, staminaSize);
                staminaHooked = true;
                printf("[Z] Бесконечная стамина включена!\n");
                (*Msg)("- [Z] Бесконечная стамина включена!\n");

            }
            else if (staminaHooked) {

                unhook(staminaBytes, staminaAddress, staminaSize);
                staminaHooked = false;
                printf("[Z] Бесконечная стамина выключена!\n");
                (*Msg)("! [Z] Бесконечная стамина выключена!\n");

            }
        }

        //Super Speed!
        if (GetAsyncKeyState(VK_HOME)) {

            if (!speedHooked) {

                hook(speedAddress, speedFunction, speedSize);
                speedHooked = true;
                printf("[Z] Супер скорость включена!\n");
                (*Msg)("- [Z] Супер скорость включена!\n");

            }
            else if (speedHooked) {

                unhook(speedBytes, speedAddress, speedSize);
                speedHooked = false;
                printf("[Z] Супер Скорость выключена!\n");
                (*Msg)("! [Z] Супер Скорость выключена!\n");

            }
        }
        
        //Money hack
        if (GetAsyncKeyState(VK_DELETE)) {

            int32_t* money = (int32_t*)getAddress(player, moneyOffset, 4);
            //*money += 150000;
            
            if (*money + 50000 <= 150000) {

                *money += 50000;

            } else {
                
                int32_t difference = 150000 - *money;
                *money += difference;

            }
            
        }
        
        //Gravity hack
        if (GetAsyncKeyState(VK_NEXT)) {

            if (!gravityChanged) {

                *gravity = -4.0f;
                gravityChanged = true;
                printf("[Z] Гравитация Понижена!\n");
                (*Msg)("- [Z] Гравитация Понижена!\n");

            }
            else if (gravityChanged) {

                *gravity = originalGravity;
                gravityChanged = false;
                printf("[Z] Гравитация Стабилизирована!\n");
                (*Msg)("! [Z] Гравитация Стабилизирована!\n");

            }

        }
        //teleport
        if (GetAsyncKeyState(VK_RSHIFT)) {

            bool isSpectating = *(bool*)(xrEngine + 0x99344);

            if (isSpectating && NULL != playerPositionStruct && NULL != demoRecordStruct) {

                printf("spectator = %d\n", isSpectating);
                float* x = (float*)playerPositionStruct;
                float* y = (float*)playerPositionStruct + 1;
                float* z = (float*)playerPositionStruct + 2;

                float* xDemo = (float*)((char*)demoRecordStruct + 0x34);
                float* yDemo = (float*)((char*)demoRecordStruct + 0x38);
                float* zDemo = (float*)((char*)demoRecordStruct + 0x3C);

                *x = *xDemo;
                *y = *yDemo;
                *z = *zDemo;

            }
        }

        //esp
        if (GetAsyncKeyState(VK_SNAPSHOT)) {

            esp = !esp;

        }

        if (GetAsyncKeyState(0x4B)) {

            /*
			killingPlayer = true;
			for (int i = 0; i < entityCounter; ++i) {
                if (NULL == entityList[i]) continue;
				playerToKillID = *(uint16_t*)(entityList[i] + 0xA4);
				(*Kill)();
			}
			killingPlayer = false;
			killingPlayer = true;
			playerToKillID = *(uint16_t*)(entityList[0] + 0xA4);
			(*Kill)();
			killingPlayer = false;
            */
        }

        if (liquidate) {
			killingPlayer = true;
			playerToKillID = *(uint16_t*)(entityList[liquidationID] + 0xA4);
			(*Kill)();
			killingPlayer = false;
            liquidate = false;
        }

        if (GetAsyncKeyState(0x4C)) {

                for (int i = 0; i < entityCounter; ++i) {
                    if (NULL != entityList[i]) printf("Player located! At address %x\n    His name is %s\n    His ID is %x\n    His X position is %f\n", entityList[i], (char*)entityList[i] + 0x30C, i, *(float*)(entityList[i] + 0xEC));
                }

        }

        Sleep(100);

    }

    //Cleanup
    printf("Боровской чит Им.Борова расформирован :(\n");
    (*Msg)("! Боровской чит Им.Борова расформирован :(");
    if (staminaHooked) {

        unhook(staminaBytes, jumpStaminaAddress, staminaSize);
        unhook(staminaBytes, staminaAddress, staminaSize);

	}
    if (speedHooked) unhook(speedBytes, speedAddress, speedSize);
    if (weightHooked) unhook(weightBytes, weightAddress, weightSize);
    if (spectatorHooked) unhook(spectatorBytes, spectatorAddress, spectatorSize);
    if (gravityChanged) *gravity = originalGravity;
    if (recoilHooked) unhook(recoilBytes, recoilAddress, recoilSize);

    //TODO: unhook DeviceIoControl
    unhook(demoCordsBytes, demoCordsAddress, demoCordsSize);
    unhook(playerPositionBytes, playerPositionAddress, playerPositionSize);
    unhook(hashBytes, hashAddress, hashSize);
	unhook(nameBytes, nameAddress, nameSize);
    esp = false;
    Sleep(1000);
    unhook(endSceneBytes, directx + 0x64060, 7);

    FreeConsole();
    FreeLibraryAndExitThread(instance, 0);

}

bool WINAPI DllMain(HINSTANCE instance, uint32_t reason, intptr_t reserved) {

    if (DLL_PROCESS_ATTACH == reason) {

        DisableThreadLibraryCalls(instance);
        HANDLE thread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)initialize, instance, 0, NULL);

    }

    return true;

}
