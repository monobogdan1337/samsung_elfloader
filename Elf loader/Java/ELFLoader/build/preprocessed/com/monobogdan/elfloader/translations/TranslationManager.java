/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

package com.monobogdan.elfloader.translations;

import javax.microedition.midlet.MIDlet;

/**
 *
 * @author фвьшт
 */
public class TranslationManager {
    
    public interface Translation
    {
        public int ELF_LIST_TITLE = 0;
        public int ELF_OPEN = 1;
        public int ELF_GET_INFO = 2;
        
        
        public String getTranslatedString(int idx);
    }
    
    private static Translation currentTranslation;
    
    public static void initialize()
    {
        if(currentTranslation != null)
            throw new IllegalStateException("TranslationManager is already initialized");
        
        // Pick current translation based on locale
        
    }
    
    public static String getString(int idx)
    {
        return currentTranslation.getTranslatedString(idx);
    }
    
    public static String getLocale()
    {
        return "";
    }
}
