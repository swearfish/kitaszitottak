/*
	game/ui.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __UI_H__
#define __UI_H__

char *UNICODE_to_UTF8(char *utf8, size_t utf8_len, const wchar_t *unicode, size_t uni_len);

#define RELPOS(x,w)	((float)(x)/(float)(w))

#define ABSPOSX(x)	((x)/1024.0f)
#define ABSPOSY(y)	((y)/768.0f)

namespace GUI
{
	void Initialize(Ogre::RenderWindow *window, Ogre::SceneManager* smgr);
	void Finalize();

	Ogre::SceneManager *getSceneManager(); 
	CEGUI::OgreCEGUIRenderer *getRenderer();
	CEGUI::System *getSystem();
	CEGUI::Window *getRoot();
	CEGUI::Font *getMiniFont();

	void setCursor(bool Cross);
};

#endif