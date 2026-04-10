/*
	game/ui.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"
#include "ui.h"

using namespace Ogre;
using namespace CEGUI;

char *UNICODE_to_UTF8(char *utf8, size_t utf8_len, const wchar_t *unicode, size_t uni_len)
{
    int i, j;

    for (i = 0, j = 0; i < uni_len && j < utf8_len; ++i, ++j)
    {
    if (unicode[i] < 0x80)
    {
        utf8[j] = unicode[i] & 0x7F;
    }
    else if (unicode[i] < 0x800 && j+1 < utf8_len)
    {
        utf8[j] = 0xC0 | (unicode[i] >> 6);
        utf8[++j] = 0x80 | (unicode[i] & 0x3F);
    }
    else if (unicode[i] < 0x10000 && j+2 < utf8_len)
    {
        utf8[j] = 0xE0 | (unicode[i] >> 12);
        utf8[++j] = 0x80 | ((unicode[i] >> 6) & 0x3F);
        utf8[++j] = 0x80 | (unicode[i] & 0x3F);
    }
    else if (unicode[i] < 0x200000 && j+3 < utf8_len)
    {
        utf8[j] = 0xF0 | (unicode[i] >> 18);
        utf8[++j] = 0x80 | ((unicode[i] >> 12) & 0x3F);
        utf8[++j] = 0x80 | ((unicode[i] >> 6) & 0x3F);
        utf8[++j] = 0x80 | (unicode[i] & 0x3F);
    }
    else if (unicode[i] < 0x4000000 && j+4 < utf8_len)
    {
        utf8[j] = 0xF8 | (unicode[i] >> 24);
        utf8[++j] = 0x80 | ((unicode[i] >> 18) & 0x3F);
        utf8[++j] = 0x80 | ((unicode[i] >> 12) & 0x3F);
        utf8[++j] = 0x80 | ((unicode[i] >> 6) & 0x3F);
        utf8[++j] = 0x80 | (unicode[i] & 0x3F);
    }
    else if (unicode[i] < 0x80000000 && j+5 < utf8_len)
    {
            utf8[j] = 0xFC | (unicode[i] >> 30);
        utf8[++j] = 0x80 | ((unicode[i] >> 24) & 0x3F);
        utf8[++j] = 0x80 | ((unicode[i] >> 18) & 0x3F);
        utf8[++j] = 0x80 | ((unicode[i] >> 12) & 0x3F);
        utf8[++j] = 0x80 | ((unicode[i] >> 6) & 0x3F);
        utf8[++j] = 0x80 | (unicode[i] & 0x3F);
    }
    }

    utf8[j] = 0;

    return utf8;
}

namespace GUI {
	static WindowManager *wmgr;
    static OgreCEGUIRenderer* mGUIRenderer;
	static System* mGUISystem;
	static Window* myRoot;
	static CEGUI::Font *MiniFont;
	static Ogre::SceneManager* mSceneManager;

	void Initialize(RenderWindow *window, Ogre::SceneManager *smgr)
	{
        mGUIRenderer = new CEGUI::OgreCEGUIRenderer(window, Ogre::RENDER_QUEUE_OVERLAY, false, 3000, ST_EXTERIOR_CLOSE);
        mGUISystem = new CEGUI::System(mGUIRenderer);
		mSceneManager = smgr;
		CEGUI::Logger::getSingleton().setLoggingLevel(CEGUI::Informative);

        CEGUI::SchemeManager::getSingleton().loadScheme(
                (CEGUI::utf8*)"TaharezLook.scheme");
        mGUISystem->setDefaultMouseCursor(
                (CEGUI::utf8*)"TaharezLook", (CEGUI::utf8*)"MouseArrow");
        mGUISystem->setDefaultFont((CEGUI::utf8*)"Tahoma-12");
		
		mGUISystem->setTooltip("TaharezLook/Tooltip");

		char s[128];
		UNICODE_to_UTF8(s, 128, L"öüóõúéáûíÖÜÓÕÚÉÁÛÍ", 18);
		CEGUI::Font *fnt = mGUISystem->getDefaultFont();
		fnt->defineFontGlyphs(fnt->getAvailableGlyphs() + (utf8*)s);

		MiniFont = CEGUI::FontManager::getSingleton().createFont("tahoma-6.font");
		MiniFont->defineFontGlyphs(MiniFont->getAvailableGlyphs() + (utf8*)s);

		wmgr = WindowManager::getSingletonPtr();

		myRoot = wmgr->createWindow("DefaultWindow", "root");
        mGUISystem->setGUISheet(myRoot);
	}

	void Finalize()
	{
		CEGUI::FontManager::getSingleton().destroyFont(MiniFont);
        if(mGUISystem)
            delete mGUISystem;
        if(mGUIRenderer)
            delete mGUIRenderer;
	}

	CEGUI::OgreCEGUIRenderer *getRenderer()
	{
		return mGUIRenderer;
	}
	CEGUI::System *getSystem()
	{
		return mGUISystem;
	}
	CEGUI::Window *getRoot()
	{
		return myRoot;
	}

	CEGUI::Font *getMiniFont()
	{
		return MiniFont;
	}

	Ogre::SceneManager *getSceneManager()
	{
		return mSceneManager;
	}

	void setCursor(bool c)
	{
		if (c)
			mGUISystem->setDefaultMouseCursor(
				(CEGUI::utf8*)"TaharezLook", (CEGUI::utf8*)"MouseTarget");
		else mGUISystem->setDefaultMouseCursor(
			(CEGUI::utf8*)"TaharezLook", (CEGUI::utf8*)"MouseArrow");
	}
};