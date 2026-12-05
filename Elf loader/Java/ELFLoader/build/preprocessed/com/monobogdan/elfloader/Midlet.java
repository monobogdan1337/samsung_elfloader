/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

package com.monobogdan.elfloader;

import java.io.IOException;
import java.io.OutputStream;
import javax.microedition.io.Connector;
import javax.microedition.io.file.FileConnection;
import javax.microedition.lcdui.Alert;
import javax.microedition.lcdui.AlertType;
import javax.microedition.lcdui.Display;
import javax.microedition.midlet.*;

/**
 * @author фвьшт
 */
public class Midlet extends MIDlet {
    private Display display;
    
    private NativeCanvas currCanvas;

    public Display getDisplay() {
        return display;
    }
    
    public void runELF(String fullPath) {
        currCanvas = new NativeCanvas(this);
        getDisplay().setCurrent(currCanvas);
        currCanvas.startELF(fullPath);
    }
    
    public void startApp() {
        display = Display.getDisplay(this);
        
        ELFList list = new ELFList(this);
        display.setCurrent(list);
    }
    
    public void pauseApp() {
        
        
    }
    
    public void destroyApp(boolean unconditional) {
        if(currCanvas != null)
            currCanvas.unloadELF();
    }
}
