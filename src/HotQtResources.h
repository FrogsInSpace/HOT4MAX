// Helper to load the images embedded in hot.rc into Qt pixmaps.
// The resource type is either RT_RCDATA (default) or a custom type like L"PNG". The image format is detected from the data (.bmp, .png, ...).
#pragma once

#include <windows.h>
#include <QtGui/QColor>
#include <QtGui/QPainter>
#include <QtGui/QPixmap>

extern HINSTANCE hInstance;

inline QPixmap HotLoadPixmap(int resourceId, LPCWSTR resourceType = RT_RCDATA)
{
	QPixmap pixmap;

	HRSRC res = FindResourceW(hInstance, MAKEINTRESOURCEW(resourceId), resourceType);
	if (res == nullptr)
		return pixmap;

	HGLOBAL handle = LoadResource(hInstance, res);
	const void* data = (handle != nullptr) ? LockResource(handle) : nullptr;
	const DWORD size = SizeofResource(hInstance, res);

	if (data != nullptr && size > 0)
		pixmap.loadFromData(static_cast<const uchar*>(data), static_cast<uint>(size));

	return pixmap;
}

// Returns a copy of the pixmap with all visible pixels set to the given color. The alpha channel is kept, so edges stay antialiased.
inline QPixmap HotTintPixmap(const QPixmap& source, const QColor& color)
{
	QPixmap tinted(source);
	if (tinted.isNull())
		return tinted;

	QPainter painter(&tinted);
	painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
	painter.fillRect(tinted.rect(), color);
	painter.end();

	return tinted;
}
