/**
 * ELFLoader definition file
 * 
 * ©2026 Bogdan Nikolaev. All rights reserved.
 */
#ifndef ELF_LOADER_H
#define ELF_LOADER_H

#include <stddef.h>
#include <stdint.h>
#include <functionlib.h>
#include <hook.h>

/* Commands */
#define COMMAND_LOAD "ELF.Load"
#define COMMAND_UPDATE "ELF.Update"
#define COMMAND_KEYPRESS "ELF.KeyPress"
#define COMMAND_KEYRELEASE "ELF.KeyRelease"

void elAssignFunctions(FirmwareFuncs_t* funcs);

void elLoad();
void elUpdate();
void elKeyCode();
void elUnload();

#endif