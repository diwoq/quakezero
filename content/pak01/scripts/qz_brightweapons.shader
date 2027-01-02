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
