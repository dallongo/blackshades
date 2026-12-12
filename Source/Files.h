#ifndef _FILES_H_
#define _FILES_H_

#include <stdio.h>
#include <stdlib.h>			// Header File For Standard functions
#include <string.h>
#include <ctype.h>
#include <cstdarg>
#include <cmath>
#include <iostream>
#include <fstream>
#include <GL/gl.h>
#include <GL/glu.h>

#include "Support.h"

/**> Files Opening <**/
class Files
{
	public:
		int sFile;

		int OpenFile(char *Name);
		Files() : sFile(-1) { } 

		void EndLoad();
};
	
#endif