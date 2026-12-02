// Parameter block and parameter IDs of the Hot4Max modifier.
// Kept free of any includes, so that the Qt UI code can use the IDs without pulling in the 3ds Max headers of the modifier.
#pragma once

enum {
	hot_params
};

enum {
	hot_resolution,
	hot_size,
	hot_windspeed,
	hot_waveheight,
	hot_shortestwave,
	hot_choppiness,
	hot_winddirection,
	hot_dampreflection,
	hot_windalign,
	hot_oceandepth,
	hot_time,
	hot_seed,
	hot_interpolation,
	hot_scale,
	hot_dochop,
	hot_dofoam,
	hot_foamscale
};
