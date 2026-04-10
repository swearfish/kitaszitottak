
#include "afx.h"
#include "game/scenemgr.h"
#include "game/listener.h"
#include "game/ui/ui.h"
#include "game/soundengine.h"
#include "fmod.h"
#include "fmod_errors.h"
#include "game/menu/options.h"

using namespace Ogre;

int WINAPI WinMain(
				   HINSTANCE hInstance,  // handle to current instance
				   HINSTANCE hPrevInstance,  // handle to previous instance
				   LPSTR lpCmdLine,      // pointer to command line
				   int nCmdShow          // show state of window
				   )
{
	srand(GetTickCount());
	int result = 0;
	Root* root = new Root();
	SoundEngine* soundeng = new SoundEngine();
	MyFrameListener *mFrameListener = NULL;
	try{
		if (!root->showConfigDialog())
			return -1;

		ConfigFile cf;
		cf.load("resources.cfg");

		// Go through all sections & settings in the file
		ConfigFile::SectionIterator seci = cf.getSectionIterator();

		String secName, typeName, archName;
		while (seci.hasMoreElements())
		{
			secName = seci.peekNextKey();
			ConfigFile::SettingsMultiMap *settings = seci.getNext();
			ConfigFile::SettingsMultiMap::iterator i;
			for (i = settings->begin(); i != settings->end(); ++i)
			{
				typeName = i->first;
				archName = i->second;
				ResourceGroupManager::getSingleton().addResourceLocation(
					archName, typeName, secName);
			}
		}

		RenderWindow* window = root->initialise(true);
		SceneManager* smgr = root->getSceneManager(ST_EXTERIOR_CLOSE);
		CGameSceneManager *gsmanager = new CGameSceneManager;
		OptionsScene *Options = new OptionsScene(smgr);
		gsmanager->addScene(L"OptionsScene",  Options);
		Options->LoadCfg();
		
		//smgr->setShadowTechnique( SHADOWTYPE_TEXTURE_MODULATIVE );

		TextureManager::getSingleton().setDefaultNumMipmaps(5); 
		ResourceGroupManager::getSingleton().initialiseAllResourceGroups();

		


		Camera *mCamera = smgr->createCamera("PlayerCam");
		mCamera->setPosition(Vector3(0,350,150));
		mCamera->lookAt(Vector3(0,70,0));
		mCamera->setNearClipDistance(5);

		Viewport* vp = window->addViewport(mCamera);
		vp->setBackgroundColour(ColourValue(0,0,0));

		mCamera->setAspectRatio(Real(vp->getActualWidth()) / Real(vp->getActualHeight()));

		smgr->setWorldGeometry("terrain.cfg");

		GUI::Initialize(window,smgr);

		soundeng->Initialize();
		soundeng->setDopplerFactor(0);
		/*soundeng->setDistanceFactor(1);
		soundeng->setRolloffFactor(1);*/
		soundeng->LoadCfg("sound.cfg");
		//soundeng->AddtoPlayList("sound\\bolero.ogg");
		soundeng->LoadSample("sound\\gun\\laser.wav","laser",true);
		soundeng->LoadSample("sound\\gun\\laser.wav","plasma",true);
		soundeng->LoadSample("sound\\gun\\distant shot.wav","machinegun",true);
		soundeng->LoadSample("sound\\DrumExplosion-03.wav","explosion",true);
		
		mFrameListener= new MyFrameListener(smgr, window, mCamera,GUI::getRenderer());
		root->addFrameListener(mFrameListener);
		
		//soundeng->PlayMusic();

		root->startRendering();
		delete gsmanager;

		soundeng->Finalize();

		if (mFrameListener)
			delete mFrameListener;

		GUI::Finalize();
	}catch (Ogre::Exception &e) {
	std::string msg = e.getFullDescription();
	OutputDebugString(msg.c_str());
	MessageBox( NULL, e.getFullDescription().c_str(), "An exception has occured!", MB_OK |   MB_ICONERROR  | MB_TASKMODAL);
	result = -1;
	}
	if (root)
		delete root;
	if (soundeng)
		delete soundeng;

	return result;
}