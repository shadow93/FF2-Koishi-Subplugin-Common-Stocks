#if defined _ff2r_koishi_stocks_included
	#endinput
#endif
#define _ff2r_koishi_stocks_included

#define KOISHIFF2R_VERSION "1.0"


/*
*	Koishi's FF2R stocks
*
*	These are common stocks shared in various subplugins that i've released,
*	but other subplugins can benefit from this include file to save time on
*	development
*/

/*
*	Boss types
*/
enum BossType
{
	BossType_NotABoss=-1,
	BossType_Boss,
	BossType_Companion,
	BossType_Minion,
	BossType_MiniBoss,
};

/*
*	Types of minions, for summoning
*	abilities
*/
enum MinionType
{
	MinionType_Default=0,
	MinionType_Robot,
	MinionType_GiantRobot,
	MinionType_Clone,
	MinionType_Custom,
};

/*
*	Determines voceline mode
*	requires voicelines to be set to 1
*	to allow greater flexibility
*/
enum VoiceMode
{
	VoiceMode_None=-1,
	VoiceMode_Normal,
	VoiceMode_Robot,
	VoiceMode_GiantRobot,
	VoiceMode_BossCatchPhrase,
	VoiceMode_CatchPhrase,
	VoiceMode_RandomBossCatchPhrase,
};

/*
* Checks if file exists, and precaches the file if it does.
* supports sounds, models, materials/decals, and particles
*
* for custom particles, a map-specific <mapname>_particles.txt file must also exist in the /maps folder
* and both server and client needs this file downloaded, so add it to the downloads section of the boss that uses the ability.
* that calls for custom particles
*
* @param filename		path to file
* @param argname		only used for logging - ability argument
* @param abname			only used for logging - ability name
* @param pname			only used for logging - plugin name
*
* @return true if file exists, false if empty path, or file does not exist
*/
stock bool IsValidFile(const char[] filename, const char[] argname, const char[] abname, const char[] pname)
{
	// empty string or file doesn't exist? return false
	if(!strlen(filename))
	{
		LogError("No file specified for %s for ability %s on plugin %s", argname, abname, pname);
		return false;
	}
	
	char filepath[PLATFORM_MAX_PATH];
	Format(filepath, sizeof(filepath), filename);
	
	// sound file has been detected,
	if(StrContains(filepath, ".mp3")!=0 || StrContains(filepath, ".wav")!=0)
	{
		if(StrContains(filepath, "sound/")<0)
		{
			Format(filepath, sizeof(filepath), "sound/%s", filename);
		}
		
		if(!FileExists(filepath))
		{
			LogError("Sound file %s could not be located. Make sure it's in the correct location", filepath);
			return false;
		}
	
		PrecacheSound(filepath);
	}
	
	// model file has been detected
	if(StrContains(filepath, ".mdl")!=0)
	{
		if(StrContains(filepath, "models/")<0)
		{
			Format(filepath, sizeof(filepath), "models/%s", filename);
		}
		
		if(!FileExists(filepath))
		{
			LogError("Model file %s could not be located. Make sure it's in the correct location", filepath);
			return false;
		}
	
		PrecacheModel(filepath);
	}
	
	// .vtf file has been detected
	if(StrContains(filepath, ".vmt")!=0)
	{
		if(StrContains(filepath, "decals/")<0 && StrContains(filepath, "materials/")<0)
		{
			Format(filepath, sizeof(filepath), "materials/%s", filename);
		}
		
		if(!FileExists(filepath))
		{
			LogError("Decal file %s could not be located. Make sure it's in the correct location", filepath);
			return false;
		}
	
		PrecacheDecal(filepath);
	}
	
	// .pcf file has been detected (particles)
	if(StrContains(filepath, ".pcf")!=0)
	{
		if(StrContains(filepath, "particles/")<0)
		{
			Format(filepath, sizeof(filepath), "particles/%s", filename);
		}
		
		// custom particles requires a max-specific particles.txt file, like vsh_hakurei_winter_particles.txt
		char cmapname[PLATFORM_MAX_PATH], ptxt[PLATFORM_MAX_PATH], dname[PLATFORM_MAX_PATH];
		GetCurrentMap(cmapname, sizeof(cmapname)); 
		Format(ptxt, sizeof(ptxt), "%s_particles.txt", cmapname);
		if(!FileExists(ptxt))
		{
			GetMapDisplayName(cmapname, dname, sizeof(dname));
			LogError("You must create %s for the current map %s for the custom particles to work and add it to the downloads section of your boss config file", ptxt, dname);
			return false;
		}
		
		if(!FileExists(filepath))
		{
			LogError("Particle file %s could not be located. Make sure it's in the correct location. You must add this to the downloads section of your boss config file", filename);
			return false;
		}
		PrecacheGeneric(filepath);
	}
	return true;
}

/*
*	Check if player team is valid
*
*	@param team 		2 is for RED team, 3 is for BLU team
*	@param override		Set to false to skip checking unassigned, Set to true to check unassigned
*	
*	@return				true if team is RED, or BLU (or unassigned if override is set to true), false if not RED or BLU
*/
stock bool IsValidTeam(int team, bool override = false)
{
	if(!override && (team<2 || team>3) || override && (team==1 || team<0 || team>3))
	{
		return false;
	}
	return true;
}

/*
*	Checks if player client is valid
*
*	@param client 			Client index
*	@param isalive			False to check all players, True to check if player is also alive
*	@param excludesourcetv	False to ignore source tv, True to exclude source tv
*	
*	@return				True if valid (or Alive), false if Invalid (or Source TV)
*/
stock bool IsValidClient(int client, bool isalive=false, bool excludesourcetv=true)
{
	if (client <= 0 || client > MaxClients) return false;
	if (excludesourcetv && IsClientSourceTV(client)) return false;
	return (isalive ? IsClientInGame(client) && IsPlayerAlive(client) : IsClientInGame(client));
}

/*
*	Counts total number of valid targets
*
*	@param client 		Client index
*	@param isalive		False to check all targets, True to check if target is also alive
*	
*	@return				number of valid targets
*/

stock int GetValidTargetCount(int client, bool isalive)
{
	int playercount;
	for(int target=1; target<=MaxClients; target++)
	{
		if(target!= client && IsValidClient(target, isalive) && GetClientTeam(target)!=GetClientTeam(client))
		{
			playercount++;
		}
	}
	return playercount;
}

/*
*	Gets the result of calculating a ratio
*	The minions and players parameters are string values to allow greater flexibility
*	to use float values or integer values
*
*	@param client 		Client index
*	@param minions		Ratio of minions (string value)
*	@param players		Ratio of players (string value)
*	
*	@return				result of ratio
*/
stock int CalculateRatio(int client, const char[] minions, const char[] players)
{
	int iminions, iplayers, tcount;
	float fminions, fplayers;
	bool isfloat[2];
	
	tcount = GetValidTargetCount(client, true);
	
	if(StrContains(minions, ".")!=1 || StrContains(players, ".")!=1) // Round float values
	{
		if(StrContains(minions, ".")!=1)
		{
			fminions=StringToFloat(minions);
			isfloat[0]=true;
		}
		if(StrContains(players, ".")!=1)
		{
			fplayers=StringToFloat(players);
			isfloat[1]=true;
		}
	}
	else // all values are solid integers
	{
		iminions = StringToInt(minions);
		iplayers = StringToInt(players);
	}
	
	if(!iminions || !iplayers) // if an empty string for some reason, then we do 1:1 ratio
	{
		if(!iminions && !isfloat[0])
		{
			iminions=1;
		}
		if(!iplayers && !isfloat[1])
		{
			iplayers=1;
		}
	}

	return RoundFloat((float(tcount) * (!isfloat[0] ? float(iminions) : fminions)) / (!isfloat[1] ? float(iplayers) : fplayers));
}

/*
*	Retrieves the classname of the current player class
*	This is especially useful when creating robot-type bosses or minions
*
*	@param class	player class
*	@param name		buffer to format class name
*	@param maxlen	size of buffer
*
*	@noreturn
*/
stock void GetTF2ClassName(TFClassType class, char[] name, int maxlen)
{
	switch (class)
	{
		case TFClass_Scout: Format(name, maxlen, "scout");
		case TFClass_Soldier: Format(name, maxlen, "soldier");
		case TFClass_Pyro: Format(name, maxlen, "pyro");
		case TFClass_DemoMan: Format(name, maxlen, "demoman");
		case TFClass_Heavy: Format(name, maxlen, "heavy");
		case TFClass_Engineer: Format(name, maxlen, "engineer");
		case TFClass_Medic: Format(name, maxlen, "medic");
		case TFClass_Sniper: Format(name, maxlen, "sniper");
		case TFClass_Spy: Format(name, maxlen, "spy");
	}
}


/*
*	Calculates how many minions we can spawn without exceeding a quota
*	useful in minion spawning abilities.
*
*	@param qty			desired amount to spawn
*	@param isalive		how many minions are currently alive		
*	@param maxlimit		maximum amount of living minions allowed
*
*	@return 			quantity of minions to summon without exceeding a quota
*/
stock int GetMaxSummonCount(int qty, int isalive, int maxlimit)
{
	int tqty = qty;
	if((isalive+qty) > maxlimit)
	{
		qty = (maxlimit-isalive);
		
		// if for some reason, we get a negative value
		if(qty<0)
		{
			qty=0;
		}
	}
	return qty;
}

/*
*	Calculates how many minions we can spawn without exceeding a quota
*	useful in minion spawning abilities.
*
*	@param client		client index
*	@param formula		string value containing an integer or a ratio (eg: 2:1)
*
*	note: if formula is set to 0, it will calculate instead by number of living players
*
*	@return 			quantity of minions to summon
*/

stock int CalculateMinionsToSummon(int client, const char[] formula)
{
	int minioncounter;
	if(!StrEqual(formula, "0") && StrContains(formula, ":")==-1) // 1 minion per living player
	{
		return GetValidTargetCount(client, true);
	}
	
	if(StrContains(formula, ":")!=0) // ratio of minion players for each living player
	{
		char minionratio[32][32];
		int count = ExplodeString(formula, " : ",minionratio, sizeof(minionratio), sizeof(minionratio));
		
		if (count > 0)
		{
			for (int c = 0; c < count; c+=2)
			{
				minioncounter = CalculateRatio(client, minionratio[c], minionratio[c+1]);
			}
		}
	}
	return minioncounter;
}

/*
*	Retrieves the type of minion summoned
*
*	@param mode		minion type (string value)
*	
*	Possible Input values:
*	TF2 Mercs:			default, human
*	TF2 Robots:			robot, clanker
*	TF2 Giant Robots:	giantrobot, giant robot, giantclanker, giant clanker
*	Clone of a boss:	Clone
*	Custom:				Path to model file (must point to a .mdl file)
*
*	@return 		minion type
*/
stock MinionType GetMinionType(const char[] miniontype)
{
	if(StrEqual(miniontype, "human") || StrEqual(miniontype, "default"))
	{
		return MinionType_Default;
	}
	else if(StrEqual(miniontype, "robot") || StrEqual(miniontype, "clanker"))
	{
		return MinionType_Robot;
	}
	else if(StrEqual(miniontype, "giant robot") || StrEqual(miniontype, "giantrobot") || StrEqual(miniontype, "giant clanker") || StrEqual(miniontype, "giantclanker"))
	{
		return MinionType_GiantRobot;
	}
	else if(StrEqual(miniontype, "clone"))
	{
		return MinionType_Clone;
	}
	else if(StrContains(miniontype, ".mdl")!=0)
	{
		return MinionType_Custom;
	}
	return MinionType_Default;
}

/*
*	Retrieves the number of living minions
*	useful in minion spawning abilities.
*
*	@param client			client index
*	@param minionowner		minion owner's client index
*	@param maxlimit			minion owner's team
*
*	@return 				number of living minions
*/
stock int GetLivingMinionCount(int client, int minionowner, TFTeam minionteam)
{
	int aliveminions=0;
	if(IsValidClient(client, true))
	{
		for(int minion=1;minion<=MaxClients;minion++)
		{
			if(IsValidClient(minion, true) && minionowner==client && GetClientTeam(client)==view_as<int>(minionteam))
			{
				aliveminions++;
			}
		}
	}
	return aliveminions;
}

/*
*	Creates a TF Annotation
*
*	@param client 		Client index
*	@param entity		Entity index
*	@param effect		
*	@param time
*	@param buffer
*	@param any			Helpful for formatting	
*
*	@return				entity
*/
stock int PrintTFAnnotation(int client, int entity, bool effect=true, float time, char[] buffer, any ...)
{
	char message[512];
	SetGlobalTransTarget(client);
	VFormat(message, sizeof(message), buffer, 6);
	ReplaceString(message, sizeof(message), "\n", "");  //Get rid of newlines
	
	Handle event = CreateEvent("show_annotation");
	if(event == INVALID_HANDLE)
	{
		return -1;
	}
	SetEventInt(event, "follow_entindex", entity);  
	SetEventFloat(event, "lifetime", time);
	SetEventInt(event, "visibilityBitfield", (1<<client));
	SetEventBool(event,"show_effect", effect);
	SetEventString(event, "text", message);
	SetEventInt(event, "id", entity); //What to enter inside? Need a way to identify annotations by entindex!
	FireEvent(event);
	return entity;
}

/*
*	Uses the HUD notification panel
*
*	@param client 		Client index
*	@param icon			Icon to show, like "leaderboard_streak"
*	@param color 		this alert can be team colored, or set to 0 for neutral
*	@param buffer		Message to display
*	@param any			Helpful for formatting
*	
*	@return				true or false
*/
stock bool PrintTFText(int client, const char[] icon="leaderboard_streak", int color=0, const char[] buffer, any ...)
{
	Handle bf;
	if(!client)
	{
		bf=StartMessageAll("HudNotifyCustom");
	}
	else
	{
		bf = StartMessageOne("HudNotifyCustom", client);
	}
	
	if(bf==null)
	{
		return false;
	}
	
	char message[512];
	SetGlobalTransTarget(client);
	VFormat(message, sizeof(message), buffer, 5);
	ReplaceString(message, sizeof(message), "\n", "");
	
	BfWriteString(bf, message);
	BfWriteString(bf, icon);
	BfWriteByte(bf, color);
	EndMessage();
	return true;
}


/*
*	Get button flag from string text
*
*	@param buttoname	Button name (IN_ prefix only)
*
*	@return				Button Flag
*/
stock int GetButtonFlag(char[] buttonname)
{
	if(!StrContains(buttonname, "IN_ATTACK", false))
		return IN_ATTACK;
	else if(!StrContains(buttonname, "IN_ATTACK2", false))
		return IN_ATTACK2;
	else if(!StrContains(buttonname, "IN_ATTACK3", false))
		return IN_ATTACK3;
	else if(!StrContains(buttonname, "IN_RELOAD", false))
		return IN_RELOAD;
	else if(!StrContains(buttonname, "IN_USE", false))
	{
		LogMessage("[Freak Fortress 2] WARNING! Boss requires '+use' as part of its abilities, please set 'tf_allow_player_use' to 1 on your server.cfg!");
		return IN_USE;
	}
	else if(!StrContains(buttonname, "IN_DUCK", false))
		return IN_DUCK;
	return IN_ATTACK3;
}