// Entry point of the Qt UI for the Hot4Max modifier.
// Intentionally free of Qt includes, so that hot.h (which defines min/max macros) does not need to see any Qt header.
#pragma once

class IParamBlock2;

namespace MaxSDK
{
	class QMaxParamBlockWidget;
}

// Creates the rollup widget for the "Ocean Parameters" parameter block. Ownership is passed to 3ds Max.
MaxSDK::QMaxParamBlockWidget* CreateHotRollupWidget(IParamBlock2& paramBlock);
