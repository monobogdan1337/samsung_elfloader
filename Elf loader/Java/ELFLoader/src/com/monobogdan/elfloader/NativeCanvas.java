/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

package com.monobogdan.elfloader;

import javax.microedition.lcdui.Alert;
import javax.microedition.lcdui.AlertType;
import javax.microedition.lcdui.Canvas;
import javax.microedition.lcdui.Graphics;
import javax.microedition.lcdui.game.GameCanvas;

/**
 *  Implements native window for ELFLoader.
 * 
 *  Note: You shouldn't use any drawing functions here, since drawing is done in ELF file directly.
 */
public class NativeCanvas extends Canvas {
    private ELFInterface elfInterface;
    private Midlet midlet;
    
    private Thread thread;
    private String loadState;
    
    public NativeCanvas(Midlet midlet)
    {
        super();
        setFullScreenMode(true);
        
        elfInterface = new ELFInterface();
        this.midlet = midlet;
    }
    
    private void showErrorMessage(String message)
    {
        midlet.getDisplay().setCurrent(new Alert("Error", message, null, AlertType.ERROR), this);
    }

    protected void keyPressed(int keyCode) {
        elfInterface.setKeyState(keyCode, true);
    }

    protected void keyReleased(int keyCode) {
        elfInterface.setKeyState(keyCode, false);
    }

    public void paint(Graphics g) {
        /*g.setColor(0, 0, 0);
        g.fillRect(0, 0, getWidth(), getHeight());
        g.setColor(255, 255, 255);
        g.drawString(elfInterface.getErrorString(), 0, 0, Graphics.LEFT | Graphics.TOP);
        g.drawString("tryLoad: " + loadState, 0, 32, Graphics.LEFT | Graphics.TOP);*/
        
        elfInterface.update();
        repaint();
    }
    
    public void startELF(String fullPath)
    {
        loadState = elfInterface.tryLoad(fullPath);
        
        /*if(!elfInterface.isSucceded(loadState)) {
            showErrorMessage(elfInterface.getErrorString(loadState) + ' ' + fullPath);
            return;
        }*/
        
        repaint();
    }
    
    public void unloadELF()
    {
        elfInterface.unload();
    }
}
