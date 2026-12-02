/*
Houdini Ocean Toolkit for Autodesk 3ds Max

Copyright (C) 2013

Guillaume Plourde, gplourde@gmail.com
Drew Whitehouse, ANU Supercomputer Facility, Drew.Whitehouse@anu.edu.au
Christian Schnellhammer, cs3d@gmx.de
Nico Rehberg, mail@nico-rehberg.de

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
*/

#include "max.h"

#include "simpmod.h"
#include "simpobj.h"
#include "iparamm2.h"

// ----------------------------------------------------------------------------------------------
// Paramblock2


// block and parameter IDs
#include "hotparams.h"

static ParamBlockDescID descVer0[] = {
	{ TYPE_FLOAT, NULL, TRUE, hot_resolution },
	{ TYPE_FLOAT, NULL, TRUE, hot_size },
	{ TYPE_FLOAT, NULL, TRUE, hot_windspeed },
	{ TYPE_FLOAT, NULL, TRUE, hot_waveheight },
	{ TYPE_FLOAT, NULL, TRUE, hot_shortestwave },
	{ TYPE_FLOAT, NULL, TRUE, hot_choppiness },
	{ TYPE_FLOAT, NULL, TRUE, hot_winddirection },
	{ TYPE_FLOAT, NULL, TRUE, hot_dampreflection },
	{ TYPE_FLOAT, NULL, TRUE, hot_windalign },
	{ TYPE_FLOAT, NULL, TRUE, hot_oceandepth },
	{ TYPE_FLOAT, NULL, TRUE, hot_time },
	{ TYPE_FLOAT, NULL, TRUE, hot_seed },
	{ TYPE_FLOAT, NULL, TRUE, hot_scale},
	{ TYPE_BOOL, NULL, TRUE, hot_interpolation},
	{ TYPE_BOOL, NULL, TRUE, hot_dochop},
	{ TYPE_BOOL, NULL, TRUE, hot_dofoam},
	{ TYPE_FLOAT, NULL, TRUE, hot_foamscale}
};

static ParamVersionDesc versions[] =
{
	ParamVersionDesc(descVer0, 17, 0)
};



// The UI is a Qt rollup (HotModRollup, see ClassDesc2::CreateQtWidget()), so no p_ui entries are needed.
// The Qt widgets are connected to the parameters by their object names, which are set to the internal parameter names (the _M("...") strings below).
static ParamBlockDesc2 hot_param_blk ( hot_params, _T("Ocean Parameters"),  0, &hotDesc, P_AUTO_CONSTRUCT + P_AUTO_UI_QT, HOT_PBLOCK_REF, 
	//
	hot_resolution, _M("Resolution"), TYPE_FLOAT, 0, IDS_RESOLUTION,
		p_default, 6.0f,
		p_range, 4.0f, MAX_RESOLUTION,
		end,
	//
	hot_size, _M("Size"), TYPE_FLOAT, 0, IDS_SIZE,
		p_default, 200.0f,
		p_range, 1.0f, 999999.0f,
		end,
	//
	hot_windspeed, _M("Wind Speed"), TYPE_FLOAT, P_ANIMATABLE, IDS_WINDSPEED,
		p_default, 30.0f,
		p_range, 0.0f, 999999.0f,
		end,
	//
	hot_waveheight, _M("Wave Height"), TYPE_FLOAT, P_ANIMATABLE, IDS_WAVEHEIGHT,
		p_default, 1.0f,
		p_range, 0.0001f, 100.0f,
		end,
	//
	hot_shortestwave, _M("Shortest Wave"), TYPE_FLOAT, P_ANIMATABLE, IDS_SHORTESTWAVE,
		p_default, 0.02f,
		p_range, 0.01f, 100.0f,
		end,
	//
	hot_choppiness, _M("Choppiness"), TYPE_FLOAT, P_ANIMATABLE, IDS_CHOPPINESS,
		p_default, 0.7f,
		p_range, 0.0f, 100.0f,
		end,
	//
	hot_winddirection, _M("Wind Direction"), TYPE_FLOAT, P_ANIMATABLE, IDS_WINDDIRECTION,
		p_default, 0.0f,
		p_range, 0.0f, 360.0f,
		end,
	//
	hot_dampreflection, _M("Damp Reflections"), TYPE_FLOAT, P_ANIMATABLE, IDS_DAMPREFLECTION,
		p_default, 1.0f,
		p_range, 0.0f, 1.0f,
		end,
	//
	hot_windalign, _M("Wind Align"), TYPE_FLOAT, P_ANIMATABLE, IDS_WINDALIGN,
		p_default, 2.0f,
		p_range, 0.01f, 10.0f,
		end,
	//
	hot_oceandepth, _M("Ocean Depth"), TYPE_FLOAT, P_ANIMATABLE, IDS_OCEANDEPTH,
		p_default, 200.0f,
		p_range, 0.01f, 3000.0f,
		end,
	//
	hot_time, _M("Time"), TYPE_FLOAT, P_ANIMATABLE, IDS_TIME,
		p_default, 0.0f,
		p_range, 0.0f, 3000.0f,
		end,
	//
	hot_seed, _M("Seed"), TYPE_FLOAT, 0, IDS_SEED,
		p_default, 0.0f,
		p_range, 0.0f, 999999.0f,
		end,
	//
	hot_scale, _M("Scale"), TYPE_FLOAT, P_ANIMATABLE, IDS_SCALE,
		p_default, 1.0f,
		p_range, 0.001f, 999999.0f,
		end,
	//
	hot_interpolation, _M("Interpolation"), TYPE_BOOL, 0, IDS_INTERPOLATION,
		p_default, TRUE, 
		end, 
	//
	hot_dochop, _M("Chop"), TYPE_BOOL, 0, IDS_DOCHOP,
		p_default, TRUE, 
		end,
	//
	hot_dofoam, _M("Foam"), TYPE_BOOL, 0, IDS_DOFOAM,
		p_default, TRUE, 
		end,
	//
	hot_foamscale, _M("Foam Scale"), TYPE_FLOAT, P_ANIMATABLE, IDS_FOAMSCALE,
		p_default, 0.0f,
		p_range, 0.0f, 2.0f,
		end,
	end
	);