# Description

ELFLoader for Samsung Swift platform based phones. Works through JVM hook, which allows us to execute native code from MIDlets, and therefore, run any executables in Java-context.



# How it works

All phones with Java-support has method **System.getProperty**, which accepts single string as parameter and used to retrieve phone properties - such as screen size, locale and etc. By hooking this, we can pass **pass JVM-events** to native code, which is basically allows us to run any native program without touching native window manager and allows us to port programs even on phones with other CPU (like C3010 with Infineon DX113E) or even non-Samsung phones.


Each JVM (JWare, JBlend, JBed) has porting layer, which has native getProperty function implementation to retrieve device-specific parameters, so by hooking this function we can accept commands from MIDlet and run any binary code. So, project is divided in four modules:

1. **getProperty** hook, which accepts two commands - **EA** (loads binary code from **/c/bin/el.bin**, which is ELFLoader itself) and **EU** (unloads binary code and free's it's memory). Any other command is passed to ELF. You can find getProperty hook implementation in ELFLoader/<model name>/gph<modelname>.c
2. ELFLoader itself (in /c/bin/el.bin). It supports commands: **ELF.Load** (loads exe file from specified path), **ELF.Update** (called on each update to redraw and update logic), **ELF.KeyPress** (called on key press), **ELF.KeyRelease** (called on key release), **ELF.Unload** (unloads it)
3. Special midlet, used to launch programs and pass events to them.
4. Programs themselves



# Installing

The install process is divided in two steps:



1. Installing patched firmware with getProperty hook
2. Copying programs and ELFLoader in phone memory, which is /e/bin/el.bin for older models like E2121B (SD-card) and /c/bin/el.bin for newer ones.



Older Swift-phones use Garua downloader flasher, which can only flash phones using UART (you need to build your own flash cable), while newer ones can be flashed through USB. 



# Porting

To port ELFLoader and hook, you need to patch your firmware (ER\_FLASH\_REGION2\_CB) getSystemProp function with code from bin/hook.bin. It can be found by pattern "70 B5 06 00 30 00 50 A1". Before patching, you need to build hook for your firmware and patch ORIGIN address in hook.ld, and also modify hook.h addresses to corresponding in your firmware.



# Supported models:

1. C3222
2. E2121B

Planned models:

1. E2222
2. SGH-E250
3. SGH-D900
4. More devices coming soon

