// CHAOS MOD: new damage every 10 seconds, effects stack. Works while sv_cheats is 1.
static CBaseEntity *ChaosPick( int monsters )
{
	CBaseEntity *list[512];
	int n = 0;
	for( int i = gpGlobals->maxClients + 1; i < gpGlobals->maxEntities && n < 512; i++ )
	{
		edict_t *e = INDEXENT( i );
		if( !e || e->free )
			continue;
		CBaseEntity *p = CBaseEntity::Instance( e );
		if( !p || !p->pev->model )
			continue;
		bool brush = ( STRING( p->pev->model ) )[0] == '*';
		if( monsters ? ( p->pev->flags & FL_MONSTER ) != 0 : brush )
			list[n++] = p;
	}
	return n ? list[RANDOM_LONG( 0, n - 1 )] : NULL;
}

static void ChaosGlitch( CBaseEntity *p )
{
	p->pev->rendermode = kRenderTransAdd;
	p->pev->renderamt = RANDOM_LONG( 60, 200 );
	p->pev->rendercolor = Vector( RANDOM_LONG( 0, 255 ), RANDOM_LONG( 0, 255 ), RANDOM_LONG( 0, 255 ) );
}

static void ChaosThink( CBasePlayer *pl )
{
	static float next = 0;
	if( CVAR_GET_FLOAT( "sv_cheats" ) == 0 || !pl->IsAlive() )
		return;
	if( next > gpGlobals->time + 10 || next == 0 ) // new map or loaded save
		next = gpGlobals->time + 10;
	if( gpGlobals->time < next )
		return;
	next = gpGlobals->time + 10;

	CBaseEntity *p;
	const char *msg = "CHAOS";
	switch( RANDOM_LONG( 0, 6 ) )
	{
	case 0: // one piece of the map gets broken colors
		if( ( p = ChaosPick( 0 ) ) ) ChaosGlitch( p );
		msg = "TEXTURE ERROR";
		break;
	case 1: // model falls apart
		if( ( p = ChaosPick( 1 ) ) ) p->pev->renderfx = RANDOM_LONG( 0, 1 ) ? kRenderFxDistort : kRenderFxExplode;
		msg = "MODEL ERROR";
		break;
	case 2: // many map objects vanish (still solid)
		for( int i = 0; i < 30; i++ )
			if( ( p = ChaosPick( 0 ) ) ) p->pev->effects |= EF_NODRAW;
		msg = "MAP CORRUPTED";
		break;
	case 3: // NPCs float away
		for( int i = 0; i < 5; i++ )
			if( ( p = ChaosPick( 1 ) ) )
			{
				p->pev->movetype = MOVETYPE_FLY;
				p->pev->flags &= ~FL_ONGROUND;
				p->pev->origin.z += 20;
				p->pev->velocity = Vector( RANDOM_FLOAT( -30, 30 ), RANDOM_FLOAT( -30, 30 ), 25 );
			}
		msg = "GRAVITY NOT FOUND";
		break;
	case 4: // AI and animations break
		for( int i = 0; i < 5; i++ )
			if( ( p = ChaosPick( 1 ) ) )
			{
				p->pev->framerate = RANDOM_FLOAT( 3, 8 );
				for( int j = 0; j < 4; j++ ) p->pev->controller[j] = RANDOM_LONG( 0, 255 );
				p->pev->angles.y = RANDOM_FLOAT( 0, 360 );
				p->pev->angles.z = RANDOM_FLOAT( -90, 90 );
			}
		msg = "AI.EXE STOPPED";
		break;
	case 5: // random weapons
	{
		static const char *w[] = { "weapon_crowbar", "weapon_9mmhandgun", "weapon_357", "weapon_shotgun",
			"weapon_crossbow", "weapon_rpg", "weapon_gauss", "weapon_hornetgun", "weapon_snark" };
		pl->RemoveAllItems( FALSE );
		for( int i = 0; i < 2; i++ ) pl->GiveNamedItem( w[RANDOM_LONG( 0, 8 )] );
		msg = "INVENTORY ERROR";
		break;
	}
	case 6: // whole screen glitch
		CLIENT_COMMAND( pl->edict(), RANDOM_LONG( 0, 1 ) ? "r_lightmap 1\n" : "gl_wireframe 1\n" );
		msg = "RENDERER ERROR";
		break;
	}
	ClientPrint( pl->pev, HUD_PRINTCENTER, msg );
}
