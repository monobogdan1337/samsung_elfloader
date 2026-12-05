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
    
    public NativeCanvas(Midlet midlet)
    {
        super();
        elfInterface = new ELFInterface();
        this.midlet = midlet;
    }
    
    private void showErrorMessage(String message)
    {
        midlet.getDisplay().setCurrent(new Alert("Error", message, null, AlertType.ERROR), this);
    }

    int x = 0;
    public void paint(Graphics g) {
        x++;
        g.setColor(255, 255, 255);
        g.fillRect(0, 0, 176, 220);
        g.setColor(0, 0, 0);
        g.drawString("Return: " + elfInterface.update(), 0, 64, Graphics.LEFT | Graphics.TOP);
        
        
        repaint();
    }
    
    public void startELF(String fullPath)
    {
        String state = elfInterface.tryLoad(fullPath);
        
        /*Graphics g = getGraphics();
        g.drawString("tryLoad: " + state, 0, 0, Graphics.LEFT | Graphics.TOP);
        g.drawString("fullPath: " + fullPath, 0, 32, Graphics.LEFT | Graphics.TOP);
        flushGraphics();*/
        
        
        
        /*if(!state.equals(ELFInterface.RESULT_OK))
        {
            showErrorMessage(elfInterface.getErrorString(state));
            return;
        }*/
        
        repaint();
    }
    
    public void unloadELF()
    {
        elfInterface.unload();
    }
}
