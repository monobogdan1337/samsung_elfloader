/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

package com.monobogdan.elfloader;

import java.io.IOException;
import java.util.Enumeration;
import javax.microedition.io.Connector;
import javax.microedition.io.file.FileConnection;
import javax.microedition.io.file.FileSystemRegistry;
import javax.microedition.lcdui.Alert;
import javax.microedition.lcdui.Command;
import javax.microedition.lcdui.Image;
import javax.microedition.lcdui.ImageItem;
import javax.microedition.lcdui.Item;
import javax.microedition.lcdui.ItemCommandListener;

/**
 *  ELFList - LCDUI view, that implements available binaries view
 * 
 */
public final class ELFList extends javax.microedition.lcdui.Form {
    private String currentDir;
    
    private Midlet midlet;
    
    private Image unknownImage;
    private Image elfImage;
    
    /**
     * Implements small file-manager, used to run and manipulate ELF files
     * @param midlet - Reference to main midlet application
     */
    public ELFList(Midlet midlet) {
        super("ELF list");
        
        this.midlet = midlet;
        
        try {
            elfImage = Image.createImage("/icon.png");
            unknownImage = Image.createImage("/unknown.png");
        } catch (IOException e) {
            throw new IllegalStateException("Unable to load icons");
        }
        
        changeDirectory("ELF/");
    }
    
    private void runELF(String fileName) {
        String fullPath = "/e/images/" + fileName; 
        
        midlet.runELF(fullPath);
    }
    
    /**
     * Inflates list items
     * @param Enumeration from FileConnection.list method
     */
    private void inflateList(Enumeration e) {
        deleteAll();
        
        // Enumerate available ELFs
        if(e != null) {
            while(e.hasMoreElements()) {
                final String str = (String)e.nextElement();

                boolean isExe = str.endsWith(".exe");
                Image image = isExe ? elfImage : unknownImage;
                
                final ImageItem item = new ImageItem(str, image, ImageItem.LAYOUT_LEFT | ImageItem.LAYOUT_NEWLINE_AFTER, str);
                if(isExe) {
                    final Command runCommand = new Command("Run", Command.OK, 1);
                    item.addCommand(runCommand);
                    
                    item.setItemCommandListener(new ItemCommandListener() {

                    public void commandAction(Command c, Item item) {
                        if(c.equals(runCommand))
                            runELF(currentDir + str);
                    }
                });
                }
                
                append(item);
            }
        }
    }
    
    /**
     * Changes directory and inflates new UI for it.
     * @param newDir Path relative to /c/images/
     */
    private void changeDirectory(String newDir)
    {
        deleteAll();
        
        try {
            FileConnection conn = (FileConnection)Connector.open("file:///images/" + newDir);
            if(!conn.exists() || !conn.isDirectory()) {
                conn = (FileConnection)Connector.open("file:///memorycard/images/" + newDir);
                
                append("Unable to open /images/" + newDir + " or /memorycard/images/" + newDir);
            }
            
            currentDir = newDir;
            inflateList(conn.list());
        } catch (IOException e)
        {
            append(e.getMessage());
        }
    }
}
