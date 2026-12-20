/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

package com.monobogdan.elfloader;

import javax.microedition.lcdui.Canvas;
import javax.microedition.lcdui.Command;
import javax.microedition.lcdui.Graphics;

/**
 *
 * @author фвьшт
 */
public class KeyCodeTester extends Canvas {
    private Midlet midlet;
    
    private int lastKey = -1;

    public KeyCodeTester(Midlet midlet) {
        this.midlet = midlet;
    }
    
    protected void keyPressed(int keyCode) {
        super.keyPressed(keyCode); //To change body of generated methods, choose Tools | Templates.
        
        lastKey = keyCode;
        repaint();
    }

    protected void paint(Graphics g) {
        g.setColor(255, 255, 255);
        g.fillRect(0, 0, getWidth(), getHeight());
        g.setColor(0, 0, 0);
        g.drawString(lastKey == -1 ? "Press any key to start" : "Last pressed key: " + lastKey, 16, 16, Graphics.LEFT | Graphics.TOP);
    }
}
