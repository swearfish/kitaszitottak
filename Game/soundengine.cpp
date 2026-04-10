/*
	game/soundengine.cpp

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#include "afx.h"
#include "soundengine.h"

const float nullvec[3] = {0,0,0};

void SoundEngine::Initialize()
{
	if (inited)
		return;
	if (FSOUND_GetVersion() < FMOD_VERSION)
		OGRE_EXCEPT(Ogre::Exception::ExceptionCodes::ERR_INTERNAL_ERROR,
		"Wrong FMOD Version!","SoundEngine::Initialize()");
	//FSOUND_SetOutput(FSOUND_OUTPUT_DSOUND); 
	//FSOUND_SetBufferSize(150);
	FSOUND_SetMinHardwareChannels(16);
	//FSOUND_SetMixer(FSOUND_MIXER_AUTODETECT);
	if (!FSOUND_Init(44100,32,0))
		OGRE_EXCEPT(Ogre::Exception::ExceptionCodes::ERR_INTERNAL_ERROR,
		"Could not init FMOD!","SoundEngine::Initialize()");

	
	//FSOUND_Sample_SetMinMaxDistance(samp1, 4.0f, 10000.0f);
	inited = true;

}

void SoundEngine::Finalize()
{
	if (!inited)
		return;
	//free stuff
	FSOUND_StopSound(FSOUND_ALL);
	if (Music)
		FSOUND_Stream_Close(Music);
	/*if (MusicPreload)
		FSOUND_Stream_Close(MusicPreload);*/
	for (SampleMap::iterator it = Files.begin(); it != Files.end(); ++it)
	{
		FSOUND_Sample_Free(it->second);
	}
	Files.clear();
	Samples.clear();
	FSOUND_Close();
	//reset handles
	Music = NULL;
	MusicHandle = -1;
	CurrentMusic = -1;
	NeedReload = false;
	inited = false;
	JumpDest = -1;
	Fadecnt = -1;
}

SoundEngine::~SoundEngine()
{
	if(inited)
		Finalize();
}

/*signed char F_CALLBACKAPI MusicEndCallBack(
	FSOUND_STREAM *stream,
	void *buff,
	int len,
	void *userdata
)
{
	if (SoundEngine::getSingleton().getListener())
		SoundEngine::getSingleton().getListener()->onMusicEnded();
	return FALSE;
}*/

void SoundEngine::AddtoPlayList(const std::string& Filename)
{
	PlayList.push_back(Filename);
}

void SoundEngine::ClearPlayList()
{
	PlayList.clear();
	NeedReload = true;
	JumpDest = -1;
	Fadecnt = -1;
}

int SoundEngine::getNextTrack()
{
	if(PlayList.empty())
		return -1;
	if (Fadecnt >=0)
		return JumpDest;
	int temp = rand()%PlayList.size();
	if(PlayList.size()>1 && temp == CurrentMusic)
	{
		++temp;
		temp = temp<PlayList.size() ? temp : 0;
	}
	return temp;
}

void SoundEngine::JumpToTrack(int tracknum, bool NeedFade)
{
	if(tracknum<0 || tracknum>=PlayList.size())
		return;
	if(NeedFade && (MusicHandle>=0))
	{
		Fadecnt = FSOUND_Stream_GetTime(Music)+2000;
		JumpDest = tracknum;
	} else {
		JumpDest = tracknum;
		PlayMusic();
	}
}

void SoundEngine::JumpToTrack(const std::string& TrackName, bool NeedFade)
{
	for(int i=0; i<PlayList.size(); ++i)
		if(PlayList[i]==TrackName)
		{
			JumpToTrack(i, NeedFade);
			return;
		}
}

void SoundEngine::PlayMusic(bool Fade)
{
	if (Fade)
	{
		JumpToTrack(getNextTrack(),true);
		return;
	}
	if(MusicHandle>=0)
	{
		FSOUND_StopSound(MusicHandle);
		MusicHandle = -1;
	}
	if(PlayList.empty())
	{
		if(Music)
			FSOUND_Stream_Close(Music);
	} else
	{
		int temp = getNextTrack();;
		if(NeedReload || temp!=CurrentMusic)
		{
			FSOUND_Stream_Close(Music);
			FSOUND_Stream_SetBufferSize(2000);
			Music = FSOUND_Stream_Open(PlayList[temp].c_str(),FSOUND_2D,0,0);
			CurrentMusic = temp;
			NeedReload = false;
		}
		if(Music)
		{
			MusicHandle = FSOUND_Stream_PlayEx(FSOUND_FREE, Music, NULL, true);
			FSOUND_SetVolume(MusicHandle,MusicVol);
			FSOUND_SetPaused(MusicHandle,FALSE);
		}
	}
}

void SoundEngine::StopMusic()
{
	if (MusicHandle>=0)
	{
		FSOUND_StopSound(MusicHandle);
		MusicHandle = -1;
	}
	CurrentMusic = -1;
	Fadecnt = -1;
}

void SoundEngine::PauseMusic()
{
	if (MusicHandle<0)
		return;
	if (FSOUND_GetPaused(MusicHandle) == TRUE)
		FSOUND_SetPaused(MusicHandle, FALSE);
	else
		FSOUND_SetPaused(MusicHandle, TRUE);
}

void SoundEngine::Update()
{
	if(!inited)
		return;
	if (MusicHandle>=0)
	{
		int MusicLen = FSOUND_Stream_GetLengthMs(Music);
		int CurrTime = FSOUND_Stream_GetTime(Music);
		if (Fadecnt>0)
		{
			if (Fadecnt-CurrTime>0)
			{
				FSOUND_SetVolume(MusicHandle, (MusicVol*(Fadecnt-CurrTime))/2000);
			} else
			{
				PlayMusic();
				Fadecnt = -1;
			}
		}
		if (CurrTime < 2000)
		{
			FSOUND_SetVolume(MusicHandle, (MusicVol*CurrTime)/2000);
		} else
		{
			if (MusicLen-CurrTime < 2000)
			{
				FSOUND_SetVolume(MusicHandle, (MusicVol*(MusicLen-CurrTime))/2000);
			}
			if (MusicLen<=CurrTime)
			{
				PlayMusic();
			}
		}
	}
	FSOUND_Update();
}

bool SoundEngine::LoadSample(const std::string& Filename, const std::string& Name, bool is3D)
{
	if (Samples.count(Name)>0)
		return true;
	SampleMap::iterator it = Files.find(Filename);
	FSOUND_SAMPLE *temp = NULL;
	if (it == Files.end())
	{
		if (is3D)
		{
			if (hw3d)
			{
			temp = FSOUND_Sample_Load(FSOUND_UNMANAGED, Filename.c_str(),FSOUND_HW3D | FSOUND_FORCEMONO,0,0);
			if (!temp)
				temp = FSOUND_Sample_Load(FSOUND_UNMANAGED, Filename.c_str(),FSOUND_FORCEMONO,0,0);
			} else
				temp = FSOUND_Sample_Load(FSOUND_UNMANAGED, Filename.c_str(),FSOUND_FORCEMONO,0,0);
		}
		else
		{
			temp = FSOUND_Sample_Load(FSOUND_UNMANAGED, Filename.c_str(),FSOUND_HW2D,0,0);
			if(!temp)
				temp = FSOUND_Sample_Load(FSOUND_UNMANAGED, Filename.c_str(),FSOUND_2D,0,0);
		}
		if (temp)
			Files[Filename]=temp;
	} else
		temp = it->second;

	if (temp)
	{
		Samples[Name] = temp;
		return true;
	} else
		return false;
}

SoundSample* SoundEngine::PlaySample(const std::string& Name, bool startpaused)
{
	SampleMap::iterator it = Samples.find(Name);
	if (it == Samples.end())
		return NULL;
	SoundSample* temp = new SoundSample(SampleDefaultVol);
	temp->PlaySample(it->second,startpaused);
	return temp;
	//FSOUND_PlaySound(
	//it->fis
}

void SoundEngine::PlayAndForget(const std::string& Name,const Vector3& Pos, float min, float max)
{
	SampleMap::iterator it = Samples.find(Name);
	if (it == Samples.end())
		return;
	int SampleHandle = FSOUND_PlaySoundEx(FSOUND_FREE, it->second, NULL, FALSE);
	if (SampleHandle>=0)
	{
		float temppos[3] = {Pos.x, Pos.y, -Pos.z};
		FSOUND_3D_SetMinMaxDistance(SampleHandle, min,max);
		FSOUND_3D_SetAttributes(SampleHandle,temppos,nullvec);
		FSOUND_SetVolume(SampleHandle, SampleDefaultVol);
		FSOUND_SetPaused(SampleHandle, FALSE);
	}
}

void SoundEngine::setListener(const Vector3& Position, const Vector3& Vel, const Vector3& Forward, const Vector3& Up)
{
	//bal kezesbõl - jobb kezes koordináta rendszerbe
	float temppos[3] = {Position.x, Position.y, -Position.z};
	float tempvel[3] = {Vel.x, Vel.y, Vel.z};

	FSOUND_3D_Listener_SetAttributes(temppos,tempvel,Forward.x,Forward.y,Forward.z,
		Up.x,Up.y,Up.z);
}
void SoundEngine::setDistanceFactor(float factor)
{
	FSOUND_3D_SetDistanceFactor(factor);
}
void SoundEngine::setDopplerFactor(float factor)
{
	FSOUND_3D_SetDopplerFactor(factor);
}
void SoundEngine::setRolloffFactor(float factor)
{
	FSOUND_3D_SetRolloffFactor(factor);
}

void SoundEngine::setMasterVol(int vol)
{
	FSOUND_SetSFXMasterVolume(vol);
}

int SoundEngine::getMasterVol()
{
	return FSOUND_GetSFXMasterVolume();
}

void SoundEngine::setMusicVol(int vol)
{
	MusicVol = vol;
	if (inited && MusicHandle>=0)
			FSOUND_SetVolume(MusicHandle,MusicVol);
}

template<> SoundEngine* Singleton<SoundEngine>::ms_Singleton = 0;
SoundEngine* SoundEngine::getSingletonPtr(void)
{
    return ms_Singleton;
}
SoundEngine& SoundEngine::getSingleton(void)
{  
    assert( ms_Singleton );  return ( *ms_Singleton );  
}

SoundSample::~SoundSample()
{
	Stop();
}

void SoundSample::PlaySample(FSOUND_SAMPLE* s,bool startpaused)
{
	Sample = s;
	Play(startpaused);
}

void SoundSample::Stop()
{
	if((Sample==NULL)||(SampleHandle<0))
		return;
	FSOUND_StopSound(SampleHandle);
	SampleHandle = -1;
}

void SoundSample::Play(bool startpaused)
{
	if (!Sample)
		return;
	Stop();
	if (startpaused)
		SampleHandle = FSOUND_PlaySoundEx(FSOUND_FREE, Sample, NULL, TRUE);
	else
		SampleHandle = FSOUND_PlaySoundEx(FSOUND_FREE, Sample, NULL, FALSE);
	FSOUND_SetVolume(SampleHandle, SampleVol);
}

void SoundSample::Pause()
{
	if (SampleHandle<0)
		return;
	if (FSOUND_GetPaused(SampleHandle) == TRUE)
		FSOUND_SetPaused(SampleHandle, FALSE);
	else
		FSOUND_SetPaused(SampleHandle, TRUE);
}

bool SoundSample::isPlaying()
{
	if (SampleHandle<0)
		return false;
	if (FSOUND_IsPlaying(SampleHandle)==TRUE)
		return true;
	else
		return false;
}

void SoundSample::set3DAttributes(const Vector3& Position, const Vector3& Vel)
{
	if(SampleHandle>=0)
	{
		//bal kezesbõl - jobb kezes koordináta rendszerbe
		float temppos[3] = {Position.x, Position.y, -Position.z};
		float tempvel[3] = {Vel.x, Vel.y, Vel.z};
		FSOUND_3D_SetAttributes(SampleHandle,temppos,tempvel);
	}
}
void SoundSample::setMinMaxDistance(float min, float max)
{
	if(SampleHandle>=0)
		FSOUND_3D_SetMinMaxDistance(SampleHandle, min,max);
}

void SoundSample::setVol(int vol)
{
	SampleVol = vol;
	if(SampleHandle>=0)
		FSOUND_SetVolume(SampleHandle, SampleVol); 
}

void SoundEngine::LoadCfg(const std::string& Filename)
{
	FILE *f = fopen(Filename.c_str(),"rt");
	if(f)
	{
/*
	void setDistanceFactor(float factor);
	//a doppler effect aránya (0 kikapcsolja)
	void setDopplerFactor(float factor);
	//elhalkulás faktor(alapból 1), a nagyobb értéknél gyorsabban halkul
	void setRolloffFactor(float factor);

*/
		float rolloff = 1.0f;
		float distance = 1.0f;
		float minbullet = 4.0f;
		float maxbullet = 1000.0f;
		float minexp =	4.0f;
		float maxexp = 1000.0f;
		float yadjust = -50.0f;
		float zadjust = -40.0f;
		int temphw = 0;
		fscanf(f,"rolloff=%f\n",&rolloff);
		fscanf(f,"distance=%f\n",&distance);
		fscanf(f,"minbullet=%f\n",&minbullet);
		fscanf(f,"maxbullet=%f\n",&maxbullet);
		fscanf(f,"minexp=%f\n",&minexp);
		fscanf(f,"maxexp=%f\n",&maxexp);
		fscanf(f,"yadjust=%f\n",&yadjust);
		fscanf(f,"zadjust=%f\n",&zadjust);
		fscanf(f,"hw3d=%d",&temphw);
		hw3d = (temphw != 0);
		fclose(f);
		setDistanceFactor(distance);
		setRolloffFactor(rolloff);
		bulletmin = minbullet;
		bulletmax = maxbullet;
		expmin = minexp;
		expmax = maxexp;
		adjusty = yadjust;
		adjustz = zadjust;

	}
}