#ifndef __AFX_H__
#define __AFX_H__

#include "ogre.h"
#include "OgreKeyEvent.h"
#include "OgreEventListeners.h"
#include "OgreStringConverter.h"
#include "OgreException.h"
#include <OgreWireBoundingBox.h>
#include <OgreSingleton.h>

#pragma warning (push)
#pragma warning( disable : 4267 )
/** This file eases an issue CEGUI has with OGRE's memory manager. Simply include this in
	any files that are going to be doing 'CEGUI stuff', rather than CEGUI.h, OgreCEGUIRender.h, 
	OgreCEGUIResourceProvider.h, and OgreCEGUITexture.h (etc). You will be in for smooth(er) 
	sailing.
**/ 

#include <OgreNoMemoryMacros.h>
#include <CEGUI/CEGUIImageset.h>
#include <CEGUI/CEGUISystem.h>
#include <CEGUI/CEGUILogger.h>
#include <CEGUI/CEGUISchemeManager.h>
#include <CEGUI/CEGUIWindowManager.h>
#include <CEGUI/CEGUIWindow.h>
#include <CEGUI/elements/CEGUICombobox.h>
#include <CEGUI/elements/CEGUIListbox.h>
#include <CEGUI/elements/CEGUIListboxTextItem.h>
#include <CEGUI/elements/CEGUIPushButton.h>
#include <CEGUI/elements/CEGUIProgressBar.h>
#include <CEGUI/elements/CEGUIScrollbar.h>
#include <CEGUI/elements/CEGUIStaticImage.h>
#include <CEGUI/elements/CEGUIStaticText.h>
#include "OgreCEGUIRenderer.h"
#include "OgreCEGUIResourceProvider.h"
#include <CEGUI/CEGUIFontManager.h>

#include <OgreMemoryMacros.h>
#pragma warning (pop)

#include "fmod.h"
#include "fmod_errors.h"


#include <map>
#include <string>
#include <vector>

#if OGRE_PLATFORM == OGRE_PLATFORM_WIN32
#define WIN32_LEAN_AND_MEAN
#include "windows.h"
#endif

#endif