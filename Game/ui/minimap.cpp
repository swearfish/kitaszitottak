#include "afx.h"
#include "minimap.h"
#include "ui.h"

#include "../universe/scenario.h"
#include "../universe/units.h"
#include "OgreTextAreaOverlayElement.h"


const int TEXSIZE = 128;

//PINGDELTA: a ping ennyivel nõ a minhez képest
const float PINGDELTASIZE = 9;
const float PINGMINSIZE = 1;
const float PINGMAXSIZE = PINGMINSIZE+PINGDELTASIZE;
const float PINGSHRINKDELTA = 19;
const float PINGSHRINKMAX = PINGMINSIZE+PINGSHRINKDELTA;
const float PINGTIME1 = 1.5;
const float PINGTIME2 = 0.5;
const float MINUNITSIZE = 2;

#define _A8R8G8B8(a,r,g,b)(b|(g<<8)|(r<<16)|(a<<24))
 //{"WhiteFlag", "RedFlag", "BlueFlag", "GreenFlag", "YellowFlag"};
const int PlayerMinimapColor[5] = {_A8R8G8B8(0xFF,0xFF,0xFF,0xFF),_A8R8G8B8(0xFF,0xFF, 0x00, 0x00),
_A8R8G8B8(0xFF, 0x00, 0x00, 0xFF), _A8R8G8B8(0xFF,0x00,0xFF,0x00),_A8R8G8B8(0xFF, 0xFF, 0xFF, 0x00)};

void MyResLoader::loadResource(Resource* resource)
{
	parent->UpdateTexture();
}

Minimap::Minimap(SceneManager* SceneMgr)
{
	resloader = new MyResLoader(this);
	//resloader->setparent(this);
	// Create the texture
	texture = TextureManager::getSingleton().createManual(
		"DynamicTexture", // name
		ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
		TEX_TYPE_2D,      // type
		TEXSIZE, TEXSIZE,         // width & height
		0,                // number of mipmaps
		PF_BYTE_BGRA,     // pixel format
		TU_DYNAMIC_WRITE_ONLY_DISCARDABLE,
		resloader); 
							

	// Create a material using the texture
	MaterialPtr material = MaterialManager::getSingleton().create(
		"DynamicTextureMaterial", // name
		ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	TextureUnitState* tustate = material->getTechnique(0)->getPass(0)->createTextureUnitState("DynamicTexture");
	tustate->setTextureFiltering(TFO_BILINEAR);
	material->getTechnique(0)->getPass(0)->setSceneBlending(SBT_TRANSPARENT_ALPHA);

		root = Root::getSingletonPtr();
		smgr = SceneMgr;

        // Retrieve CEGUI texture for the RTT
        CEGUI::Texture* rttTexture = GUI::getRenderer()->createTexture((CEGUI::utf8*)"DynamicTexture");
	
        rttImageSet = 
            CEGUI::ImagesetManager::getSingleton().createImageset(
                    (CEGUI::utf8*)"RttImageset", rttTexture);

        rttImageSet->defineImage((CEGUI::utf8*)"RttImage", 
                CEGUI::Point(0.0f, 0.0f),
                CEGUI::Size(rttTexture->getWidth(), rttTexture->getHeight()),
                CEGUI::Point(0.0f,0.0f));

        imgwin = (CEGUI::StaticImage*)CEGUI::WindowManager::getSingleton().createWindow((CEGUI::utf8*)"TaharezLook/StaticImage", (CEGUI::utf8*)"rtt");
        //imgwin->setSize(CEGUI::Size(0.2f, 0.2f));
        imgwin->setImage(&rttImageSet->getImage((CEGUI::utf8*)"RttImage"));


		myCam = smgr->getCamera("PlayerCam");

		UpdateCamera();
		
}


Minimap::~Minimap()
{
	CEGUI::WindowManager::getSingleton().destroyWindow(imgwin);
	CEGUI::ImagesetManager::getSingleton().destroyImageset(rttImageSet);
	for (TUnitarr::iterator it = Unitarr.begin(); it != Unitarr.end(); ++it)
		delete (*it);
	Unitarr.clear();

	for (TPingarr::iterator it = Pingarr.begin(); it != Pingarr.end(); ++it)
		delete (*it);
	Pingarr.clear();
	TextureManager::getSingleton().remove("DynamicTexture");  
    MaterialManager::getSingleton().remove("DynamicTextureMaterial");
	delete resloader;
}

ivec2& Clampivec2(ivec2& v)
{
	v.x = v.x>0 ? v.x : 0;
	v.x = v.x<TEXSIZE ? v.x : TEXSIZE-1;
	v.y = v.y>0 ? v.y : 0;
	v.y = v.y<TEXSIZE ? v.y : TEXSIZE-1;
	return v;
}

void Minimap::UpdateCamera()
{
	Vector3 pos = myCam->getPosition();
	campos.x = (TEXSIZE*pos.x)/1024;
	campos.y = (TEXSIZE*pos.z)/1024;
	Clampivec2(campos);
	NeedUpdate = true;
}

ivec2 Minimap::UnitPosToMinimap(const vec2& upos)
{
	return Clampivec2(ivec2( (TEXSIZE*upos.x)/World::getScenario().getMap().getMapWidth(),
		(TEXSIZE*upos.y)/World::getScenario().getMap().getMapHeight()));
}

void Minimap::AddUnit(CObject *Sender)
{
	float size = Sender->getClass().getSize()*TEXSIZE/World::getScenario().getMap().getMapWidth();
	if (size<MINUNITSIZE)
		size = MINUNITSIZE;
	Unitarr.push_back(new UnitPos(UnitPosToMinimap(Sender->getPos()), Sender,PlayerMinimapColor[0],
		size));
	
	NeedUpdate = true;
}

void Minimap::DeleteUnit(CObject *Sender)
{
	for (TUnitarr::iterator it = Unitarr.begin(); it != Unitarr.end(); ++it)
	{
		if ((*it)->unit == Sender)
		{
			delete (*it);
			Unitarr.erase(it);
			NeedUpdate = true;
			break;
		}
	}
}

void Minimap::UpdateUnit(CObject *Sender)
{
	for (TUnitarr::iterator it = Unitarr.begin(); it != Unitarr.end(); ++it)
	{
		if ((*it)->unit == Sender)
		{
			(*it)->pos = UnitPosToMinimap(Sender->getPos());
			NeedUpdate = true;
			break;
		}
	}
}

void Minimap::UpdateUnitColor(CObject *Sender)
{
	int id;
	if (Sender->getOwner()==NULL)
		id = 0;
	else id = Sender->getOwner()->getID();
	for (TUnitarr::iterator it = Unitarr.begin(); it != Unitarr.end(); ++it)
	{
		if ((*it)->unit == Sender)
		{
			(*it)->pos = UnitPosToMinimap(Sender->getPos());
			(*it)->col = PlayerMinimapColor[id];
			NeedUpdate = true;
			break;
		}
	}
}

void Minimap::Update(float t)
{
	float temp;
	float tempsize;
	for (size_t i = 0; i<Pingarr.size(); ++i)
	{
		if (Pingarr[i]->time >= Pingarr[i]->maxtime)
		{
			NeedUpdate = true;
			delete Pingarr[i];
			Pingarr.erase(Pingarr.begin()+i);
			--i;
			
		} else
		{
			if ((Pingarr[i]->phase==0) && (Pingarr[i]->time>=PINGTIME1))
			{
				++Pingarr[i]->phase;
				Pingarr[i]->lasttime = Pingarr[i]->time;
			}
			if (Pingarr[i]->phase==0)
			{
				tempsize = PINGMINSIZE+PINGSHRINKDELTA*(1-(Pingarr[i]->time/PINGTIME1));
			} else
			{
				temp = (Pingarr[i]->time-Pingarr[i]->lasttime)/PINGTIME2;
				
				if (Pingarr[i]->phase == 1)
				{
					tempsize = temp*PINGDELTASIZE+PINGMINSIZE;
					if (Pingarr[i]->time - Pingarr[i]->lasttime>=PINGTIME2)
					{
						Pingarr[i]->lasttime = Pingarr[i]->time;
						Pingarr[i]->phase = 2;
					}
				} else
				{
					tempsize = (1-temp)*PINGDELTASIZE+PINGMINSIZE;
					if (Pingarr[i]->time - Pingarr[i]->lasttime>=PINGTIME2)
					{
						Pingarr[i]->lasttime = Pingarr[i]->time;
						Pingarr[i]->phase = 1;
					}
				}
			}

			/*temp = (Pingarr[i]->lasttime-Pingarr[i]->time)/PINGTIME1;
			temp = 1-temp + (int)temp;
			Pingarr[i]->size.x = temp*PINGDELTASIZE+PINGMINSIZE;
			Pingarr[i]->size.y = Pingarr[i]->size.x;*/
			/*if (Pingarr[i]->lasttime-Pingarr[i]->time> 0.5)
			{
				Pingarr[i]->lasttime = Pingarr[i]->time;
				Pingarr[i]->visible = !Pingarr[i]->visible;
				NeedUpdate = true;
			}*/
			if (tempsize != Pingarr[i]->size)
			{
				NeedUpdate = true;
				Pingarr[i]->size = tempsize;
			}
			Pingarr[i]->time += t;
		}

	}
	if (NeedUpdate)
		UpdateTexture();
}

void Minimap::AddPing(const vec2& pos, float time)
{
	vec2 temp((TEXSIZE*pos.x)/World::getScenario().getMap().getMapWidth(),
		(TEXSIZE*pos.y)/World::getScenario().getMap().getMapHeight());
	Pingarr.push_back(new PingPos(temp,PINGSHRINKMAX,time));
}

void Minimap::AddPing(const Vector3& pos, float time)
{
	vec2 temp((TEXSIZE*pos.x)/1024,(TEXSIZE*pos.z)/1024);
	Pingarr.push_back(new PingPos(temp,PINGSHRINKMAX,time));
}

Vector3 Minimap::OnMouseDown(float x, float y)
{

	//cx-16
	//cy-22
	//return Vector3(x*1024,208,y*1024);
	return Vector3(x*1024+12,120,y*1024+60);
	//scale = TEXSIZE/128
	//myrect rec(campos.x-scale*9,campos.y-scale*16,scale*15,scale*17);
	/*campos.x = (TEXSIZE*pos.x)/1024;
	campos.y = (TEXSIZE*pos.z)/1024;*/	
	//cx-9,15
	//cy-16,17
	/*
	x*TEXSIZE = cx
	cx=(TEXSIZE*pos.x)/1024
	cx-9+7,5=cx-1,5
	cy-16+8,5=cy-7,5

	x*TEXSIZE = (TEXSIZE*pos.x)/1024-1.5*TEXSIZE/128
	x = pos.x/1024
	
	*/
}

struct myrect{
	int posx,posy,sizex,sizey;
	myrect(int px, int py, int sx, int sy):posx(px),posy(py),sizex(sx),sizey(sy){}
};

myrect& ClipRect(myrect& r)
{
	r.posx = r.posx>0 ? r.posx : 0;
	r.posx = r.posx<TEXSIZE ? r.posx : TEXSIZE-1;
	r.posy = r.posy>0 ? r.posy : 0;
	r.posy = r.posy<TEXSIZE ? r.posy : TEXSIZE-1;
	r.sizex = r.posx+r.sizex<=TEXSIZE ? r.sizex : TEXSIZE-r.posx;
	r.sizey = r.posy+r.sizey<=TEXSIZE ? r.sizey : TEXSIZE-r.posy;
	return r;
}


inline void DrawHLine(uint32* Dest, int w, uint32 col)
{
	for (; w>0; --w)
		*Dest++ = col;
}
inline void DrawVLine(uint32* Dest, int h, uint32 col)
{
	for(; h>0; --h)
	{
		*Dest = col;
		Dest += TEXSIZE;
	}
}

void FillRect(uint32* Dest,const myrect& r, uint32 col)
{
	Dest+= (r.posx+r.posy*TEXSIZE);
	uint32* DestLine = Dest;
	for(int i=0; i<r.sizey; ++i)
	{
		for(int j=0; j<r.sizex; ++j)
		{
			*Dest++ = col;
		}
		DestLine += TEXSIZE;
		Dest = DestLine;
	}
}

void DrawRectClipped(uint32* Dest,const myrect& rec, uint32 col)
{
	myrect r(rec);
	int Lines = 15;
	//1-left 2-top 4-right 8-bottom
	//a size mindig pozitív
	if (r.posx<0)
	{
		Lines &= (15-1);
		if (r.posx+r.sizex<0)
			return;
		if (r.posx+r.sizex>TEXSIZE)
		{
			Lines &= (15-4);
			r.sizex = TEXSIZE;
			r.posx = 0;
		} else
		{
			r.sizex = r.sizex+r.posx;
			r.posx = 0;
		}
	} else
	{
		if (r.posx>TEXSIZE)
			return;
		if (r.posx+r.sizex>TEXSIZE)
		{
			Lines &= (15-4);
			r.sizex = TEXSIZE-r.posx;
		}
	}

	if(r.posy<0)
	{
		Lines &= (15-2);
		if (r.posy+r.sizey<0)
			return;
		if(r.posy+r.sizey>TEXSIZE)
		{
			Lines &= (15-8);
			r.sizey = TEXSIZE;
			r.posy = 0;
		} else
		{
			r.sizey = r.sizey+r.posy;
			r.posy = 0;
		}
	} else
	{
		if (r.posy>TEXSIZE)
			return;
		if (r.posy+r.sizey>TEXSIZE)
		{
			Lines &= (15-8);
			r.sizey = TEXSIZE-r.posy;
		}
	}

	Dest+= (r.posx+r.posy*TEXSIZE);
	if (Lines & 2)
		DrawHLine(Dest,r.sizex, col);
	if (r.sizey>1)
	{
		if (Lines & 8)
			DrawHLine(Dest+(r.sizey-1)*TEXSIZE, r.sizex, col);
		if (Lines & 1)
			DrawVLine(Dest, r.sizey, col);
		if ((r.sizex>1)&&(Lines & 4))
			DrawVLine(Dest+(r.sizex-1), r.sizey, col);
	}
}

void Minimap::UpdateTexture()
{
	HardwarePixelBufferSharedPtr pixelBuffer = texture->getBuffer();
	pixelBuffer->lock(HardwareBuffer::HBL_DISCARD);
	const PixelBox& pixelBox = pixelBuffer->getCurrentLock();

	uint32* pDest = static_cast<uint32*>(pixelBox.data);
	uint32* pDestMap = pDest;
	int i,j;
	float xf,yf;
	xf = World::getScenario().getMap().getMapWidth()/TEXSIZE;
	yf = World::getScenario().getMap().getMapHeight()/TEXSIZE;
	float r = 1.5*TEXSIZE*TEXSIZE/4;
	for (j=0; j<TEXSIZE; ++j)
		for(i=0; i<TEXSIZE; ++i)
		{	
				if (!World::getScenario().getMap().ThroughWalkable(i*xf,j*yf))
					*pDestMap++ = _A8R8G8B8(0xFF, 0x88, 0x88, 0x88);
				else
					*pDestMap++ = _A8R8G8B8(0xFF, 0x55, 0x55, 0x55);
		}

	//memset(pDest,0,TEXSIZE*TEXSIZE*4);


	for (TUnitarr::iterator it = Unitarr.begin(); it != Unitarr.end(); ++it)
	{
		FillRect(pDest,ClipRect(myrect((*it)->pos.x-(*it)->size/2,(*it)->pos.y-(*it)->size/2,
			(*it)->size,(*it)->size)),(*it)->col);
	}

	float scale = TEXSIZE/128;
	for(TPingarr::iterator it = Pingarr.begin(); it != Pingarr.end(); ++it)
	{
	/*if (!(*it)->visible)
		continue;*/
		DrawRectClipped(pDest, myrect((*it)->pos.x-scale*(*it)->size,(*it)->pos.y-scale*(*it)->size,
										scale*(*it)->size*2, scale*(*it)->size*2), _A8R8G8B8(255, 255, 255, 255));
	

	}


	//hacky itt projekció kellene :)

	myrect rec(campos.x-scale*9,campos.y-scale*16,scale*15,scale*17);
	DrawRectClipped(pDest,rec,_A8R8G8B8(255, 0, 255, 0));
	if (scale>1)
	{
		for(i=0; i<3; ++i)
		{
		rec.posx +=1;
		rec.posy +=1;
		rec.sizex -=2;
		rec.sizey -=2;
		DrawRectClipped(pDest,rec,_A8R8G8B8(255, 0, 255, 0));
		}
	}

	/*FillRect(pDest,ClipRect(myrect(campos.x,campos.y,
			2,2)),_A8R8G8B8(255, 255, 255, 255));*/
	//levágjuk a kört
	/*for (j=0; j<TEXSIZE; ++j)
	{
		pDestMap = pDest+j*TEXSIZE;
		for(i=0; i<TEXSIZE; ++i)
		{
			if ((i-TEXSIZE/2)*(i-TEXSIZE/2)+(j-TEXSIZE/2)*(j-TEXSIZE/2)>=r)
				*pDestMap++ = 0;
			else
				break;
		}
	}

	for (j=0; j<TEXSIZE; ++j)
	{
		pDestMap = pDest+j*TEXSIZE+TEXSIZE-1;
		for(i=TEXSIZE; i>=0; --i)
		{
			if ((i-TEXSIZE/2)*(i-TEXSIZE/2)+(j-TEXSIZE/2)*(j-TEXSIZE/2)>=r)
				*pDestMap-- = 0;
			else
				break;
		}
	}*/
	pixelBuffer->unlock();
	NeedUpdate = false;
}

/*      
load background image
Image image;

        image.load( mHeightmapName );

        //check to make sure it's 2^n + 1 size.
        if ( image.getWidth() != image.getHeight() ||
            ! _checkSize( image.getWidth() ) )
        {
            String err = "Error: Invalid heightmap size : " +
                StringConverter::toString( image.getWidth() ) +
                "," + StringConverter::toString( image.getHeight() ) +
                ". Should be 2^n+1, 2^n+1";
            OGRE_EXCEPT( Exception::ERR_INVALIDPARAMS, err, "TerrainSceneManager::loadHeightmap" );
        }

        int upperRange = 0;
        int size = image.getWidth();

        if ( image.getFormat() == PF_L8 )
        {
            upperRange = 255;

            // Parse the char data into floats
            mOptions.heightData = new Real[size*size];
            const uchar* pSrc = image. getData();
            Real* pDest = mOptions.heightData;
            for (int i = 0; i < size*size; ++i)
            {
                *pDest++ = *pSrc++ * mOptions.scale.y;
            }
        }
        else
        {
            OGRE_EXCEPT( Exception::ERR_INVALIDPARAMS, "Error: Image is not a grayscale image.",
                "TerrainSceneManager::setWorldGeometry" );
        }
*/