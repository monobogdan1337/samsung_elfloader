/**
 * EXE loader implementation
 * 
 * ©2026 Bogdan Nikolaev. All rights reserved.
 */

#include <loader.h>

/**
 * Loads EXE file from file system and stores it's pointer in ExeContext_t.
 * This function sends INIT message to exe file after loading.
 * 
 * @param fileName Absolute path to .exe file.
 * @returns ExeContext_t struct. Use ExeSendMessage to send messages to it.
 */
ExeContext_t EXELoad(const char* fileName)
{
    
}

/**
 * Unloads EXE file from memory and frees it's memory.
 * This function sends FREE message to exe file before freeing.
 * 
 * @param context Existing context
 */
void EXEUnload(ExeContext_t* context)
{

}

/**
 * Sends message to loaded EXE file.
 * 
 * @param message One of message described in Message_t structure
 * @param parameter Optional parameter. Can be pointer to struct.
 * @returns Result code from EXE message handler.
 */
int32_t EXESendMessage(ExeContext_t* context, Message_t message, uint32_t parameter)
{
    ExeMessage_t msg;
    msg.Message = message;
    msg.Parameter = parameter;

    //if(context->main)
    //   return context->main(&msg, &elFuncs);

    return -1;
}