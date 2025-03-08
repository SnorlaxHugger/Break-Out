#pragma once

class sound {
public:
	std::string strID;
	AEAudio audio;
	AEAudioGroup group;
	int grpID;

	sound(std::string strID, AEAudio audio, AEAudioGroup group, int grpID) 
		: strID{ strID }, audio{ audio }, group{ group }, grpID{ grpID } {};
};

class soundManager{
public:
	std::vector<sound*> audiolist;

	soundManager() = default;
	~soundManager()
	{
		for (sound*& s : audiolist)
			delete s;
	}

	void load(const char* filename, std::string stringID, int groupID, bool is_bgm = 0)
	{
		AEAudio audio = AEAudioLoadSound(filename);
		if (is_bgm)
			audio = AEAudioLoadMusic(filename);

		AEAudioGroup grp = AEAudioCreateGroup();
		for (sound*& s : audiolist) 
		{
			if (s->grpID == groupID)
				grp = s->group;
		}
		if (AEAudioIsValidAudio(audio) && AEAudioIsValidGroup(grp)) 
		{
			sound* validAudio = new sound(stringID, audio, grp, groupID);
			audiolist.push_back(validAudio);
		}
		else
			return;
	}

	// vol and pitch is 0 to 1 and loop 0 means play once 1 means twice and -1 means forever
	void play(std::string stringID, s32 loop = 0, float volume = 0.5f, float pitch = 1.0f)
	{
		for (sound*& s : audiolist)
		{
			if (s->strID == stringID)
				AEAudioPlay(s->audio, s->group, volume, pitch, loop);
		}
	}

	void play_group(int groupID, s32 loop = 0, float volume = 0.5f, float pitch = 1.0f)
	{
		for (sound*& s : audiolist)
		{
			if (s->grpID == groupID)
				AEAudioPlay(s->audio, s->group, volume, pitch, loop);
		}
	}

	AEAudioGroup* getGrpbyID(int groupID)
	{
		for (sound*& s : audiolist)
		{
			if (s->grpID == groupID)
				return &s->group;
		}
		return nullptr;
	}

	/*  list of sound names XD cos i have goldfish memory
	* 
	*	main menu grp is 0
	*	in game grp is 1
	* 
	*	gameBGM <-- for game back ground music
	*	mmBGM <---- for main menu bgm
	* 
	*/

};
