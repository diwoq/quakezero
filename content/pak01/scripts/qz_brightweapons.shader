qzBrightWeapon
{
	nopicmip
	sort 9
	{
		map $whiteimage
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen entity
		alphaGen entity
		alphaFunc GT0
		depthWrite
	}
}

qzBrightAlt
{
	sort 15
	{
		map gfx/misc/qz_brightwave.tga
		blendFunc GL_SRC_ALPHA GL_ONE
		tcMod transform 0.5 0 0 0.5 0.25 0.25
		tcMod rotate 30
		tcMod scroll 1 .1
		rgbGen entity
		alphaGen entity
		alphaFunc GT0
		depthWrite
	}
}

qzBrightFlag
{
	nopicmip
	sort 9
	cull none
	{
		map $whiteimage
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen entity
		alphaGen entity
		alphaFunc GT0
		depthWrite
	}
}

qzBrightFlagAlt
{
	sort 15
	cull none
	{
		map gfx/misc/qz_brightwave.tga
		blendFunc GL_SRC_ALPHA GL_ONE
		tcMod transform 0.5 0 0 0.5 0.25 0.25
		tcMod rotate 30
		tcMod scroll 1 .1
		rgbGen entity
		alphaGen entity
		alphaFunc GT0
		depthWrite
	}
}
