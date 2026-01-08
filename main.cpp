#include <iostream>
#include <windows.h>
#include <mmsystem.h>
#include "loginPage.h"
using namespace std;
#pragma comment(lib, "winmm.lib")


int main() {
    PlaySound(TEXT("A Twinkle In The Sky.wav"),nullptr, SND_ASYNC | SND_LOOP);
    loginPage::loginRun();
}
