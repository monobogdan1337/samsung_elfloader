/*
 * Implements ELFInterface - interface to getPropertyHook and ELFLoader itself.
 *
 * @author monobogdan
 */

package com.monobogdan.elfloader;

/**
 * Class, that implement interface with getProperty hook and ELFLoader.
 * 
 * How it works:
 * <ul>
 *  <li>invokeCommand calls System.getProperty method</li>
 *  <li>KNI implementation converts passed string from UTF-8 to ASCII and passes it to so-called vendor property getter</li>
 *  <li>We hook this getter to allow executing custom commands</li>
 * </ul>
 * 
 * The getProperty hook supports only two commands: EL, which loads ELFLoader code from /c/bin/el.bin to RAM and then passes all next commands to it.
 * And EU, which unloads ELFLoader and ELF code from RAM.
 * 
 * ELFLoader command list:
 * <ul>
 *  <li>ELF.Load "Path/to/ELF-file" - loads executable file to memory and it's dependencies. See load method.</li>
 *  <li>ELF.Update - sends update event to ELF, which allows us to draw UI and process user commands. See update method.</li>
 *  <li>ELF.KeyPress keyCode - sends key press event to ELF. See keyEvent method.</li>
 *  <li>ELF.KeyRelease keyCode - sends key release event to ELF. See keyEvent method.</li>
 * </ul>
 * 
 * To load another ELF, you need to restart the midlet.
 */
public class ELFInterface {
    private final String HOOK_LOAD_COMMAND = "EA"; //<! Load command, which forces hook to load binary from ELF_LOADER_FILE_PATH
    private final String HOOK_UNLOAD_COMMAND = "EU";
    
    private final String EL_LOAD_COMMAND = "ELF.Load";
    private final String EL_UPDATE_COMMAND = "ELF.Update";
    private final String EL_KEYPRESS_COMMAND = "ELF.KeyPress";
    private final String EL_KEYRELEASE_COMMAND = "ELF.KeyRelease";
    
    public static final String RESULT_OK = "EOK";
    public static final String RESULT_HOOK_NOT_INSTALLED = "EHNI";
    public static final String RESULT_UNABLE_TO_OPEN_LOADER = "EUTOL";
    public static final String RESULT_MALLOC_FAILED = "EMF";
    public static final String RESULT_READ_FAILED = "ERF";
    
    public static final String ELF_INTERFACE_VERSION = "1.0";
    
    /**
     * ELFInterface constructor. Does nothing, and therefore empty
     */
    public ELFInterface()
    {
        
    }
    
    /**
     * Attempts to load ELFLoader in memory
     * 
     * @return RESULT_OK, if everything is OK, or RESULT_ERROR otherwise.
     */
    public String tryLoad(String elfFileName)
    {
        String result = invokeCommand(HOOK_LOAD_COMMAND);
        
        if(result == null)
            return RESULT_HOOK_NOT_INSTALLED; // getProperty returns null if EL command is not available
        else
        {
            if(!result.equals(RESULT_OK)) // Return error result if hook is present, but it can't load ELFLoader (EL returned not EOK)
                return result;
        }
        
        return invokeCommand(EL_LOAD_COMMAND + ' ' + elfFileName);
    }
    
    /**
     * Checks if string returned by hook is succeded
     * @param result Result returend by tryLoad
     * @return true if OK, false if not
     */
    public boolean isSucceded(String result) {
        return result.equals("EOK");
    }
    
    /**
     * Unloads ELFLoader and program from memory
     */
    public void unload()
    {
        invokeCommand(HOOK_UNLOAD_COMMAND);
    }
    
    /**
     * Send update event to ELFLoader
     */
    public String update()
    {
        return invokeCommand(EL_UPDATE_COMMAND);
    }
    
    /**
     * Send key event to ELFLoader
     * 
     * @param keyCode Device-idependent key code
     * @param pressed true if key is pressed, false if not
     */
    public void setKeyState(int keyCode, boolean pressed)
    {
        /* We don't use StringBuffer here, since it causes allocation in any case */
        if(pressed)
            invokeCommand(EL_KEYRELEASE_COMMAND + ' ' + keyCode);
        else
            invokeCommand(EL_KEYPRESS_COMMAND + ' ' + keyCode);
    }
   
    /**
     * Converts hook error string to readable string result.
     * @param error returned from invokeCommand/tryLoad
     * @return Readable string, or error if it's not found.
     */
    public String getErrorString(String error)
    {
        if(error.equals(RESULT_OK))
            return "OK";
        
        if(error.equals(RESULT_HOOK_NOT_INSTALLED))
            return "Hook is not installed";
        
        if(error.equals(RESULT_UNABLE_TO_OPEN_LOADER))
            return "Unable to open file /c/bin/el.bin";
        
        if(error.equals(RESULT_MALLOC_FAILED))
            return "Dynamic memory allocation failed. Please reboot device.";
        
        if(error.equals(RESULT_READ_FAILED))
            return "fread call failed. Probably file is corrupted.";
        
        return error; // Just 
    }
   
    /**
     * Sends command to hook/ELFLoader using System.getProperty
     * @param command - String command.
     * @return Result, or null if operation is not supported or hook is not installed.
     */
    public String invokeCommand(String command)
    {
        String result = System.getProperty(command);
        
        return result;
    }
}
