#include <windows.h>
#include <string>
#include <fstream>
#include "resource.h"

bool extractResource(int resourceID, const std::string& outputPath) {
    HRSRC hResource = FindResource(NULL, MAKEINTRESOURCE(resourceID), RT_RCDATA);
    if (!hResource) return false;
    
    HGLOBAL hLoadedResource = LoadResource(NULL, hResource);
    if (!hLoadedResource) return false;
    
    LPVOID pLockedResource = LockResource(hLoadedResource);
    if (!pLockedResource) return false;
    
    DWORD dwResourceSize = SizeofResource(NULL, hResource);
    if (dwResourceSize == 0) return false;
    
    std::ofstream file(outputPath, std::ios::binary);
    if (!file.is_open()) return false;
    
    
    file.write((char*)pLockedResource, dwResourceSize);
    file.close();
    
    return true;
}

bool setWallpaper(const std::string& imagePath) {
    std::wstring wPath(imagePath.begin(), imagePath.end());
    return SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0, (PVOID)wPath.c_str(), 
                                  SPIF_UPDATEINIFILE | SPIF_SENDCHANGE) != 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    char tempPath[MAX_PATH];
    GetTempPathA(MAX_PATH, tempPath);
    std::string wallpaperPath = std::string(tempPath) + "wallpaper.png";
    
    if (extractResource(IDR_WALLPAPER, wallpaperPath)) {
        setWallpaper(wallpaperPath);
    }
    
    return 0;
}