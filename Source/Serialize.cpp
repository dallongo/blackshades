#include <unistd.h>

#include "Models.h"
#include "Quaternions.h"
#include "Serialize.h"

/* these all read big-endian data */
/* every function returns 1 on success, 0 on a short/failed read */

int ReadBool(int fd, int count, bool *b)
{
	while (count--) {
		unsigned char buf[1];
		
		if (read(fd, buf, 1) != 1) {
			fprintf(stderr,"Serialize: failed to read bool at offset %ld (truncated file?)\n",(long)lseek(fd,0,SEEK_CUR));
			return 0;
		}
		
		*b = (buf[0] != 0) ? true : false;
		
		b++;
	}
	
	return 1;
}

int ReadShort(int fd, int count, short *s)
{
	while (count--) {
		unsigned char buf[2];
		
		if (read(fd, buf, 2) != 2) {
			fprintf(stderr,"Serialize: failed to read short at offset %ld (truncated file?)\n",(long)lseek(fd,0,SEEK_CUR));
			return 0;
		}
		
		*s = (short)((buf[0] << 8) | buf[1]);
		
		s++;
	}
	
	return 1;
}

int ReadInt(int fd, int count, int *s)
{
	while (count--) {
		unsigned char buf[4];
		
		if (read(fd, buf, 4) != 4) {
			fprintf(stderr,"Serialize: failed to read int at offset %ld (truncated file?)\n",(long)lseek(fd,0,SEEK_CUR));
			return 0;
		}
		
		*s = (int)((buf[0] << 24) | (buf[1] << 16) | (buf[2] << 8) | buf[3]);
		
		s++;
	}
	
	return 1;
}

union intfloat {
	int i;
	float f;
} intfloat;

int ReadFloat(int fd, int count, float *f)
{
	union intfloat infl;
	
	while (count--) {
		if(!ReadInt(fd, 1, &(infl.i))){
			return 0;
		}
		
		*f = infl.f;
		
		f++;
	}
	
	return 1;
}

int ReadXYZ(int fd, int count, XYZ *xyz)
{
	while (count--) {
		if(!ReadFloat(fd, 1, &(xyz->x)))return 0;
		if(!ReadFloat(fd, 1, &(xyz->y)))return 0;
		if(!ReadFloat(fd, 1, &(xyz->z)))return 0;
		
		xyz++;
	}
	
	return 1;
}

int ReadTexturedTriangle(int fd, int count, TexturedTriangle *tt)
{
	while (count--) {
		short pad;
		if(!ReadShort(fd, 3, tt->vertex))return 0;
		if(!ReadShort(fd, 1, &pad))return 0; /* crud */
		if(!ReadFloat(fd, 1, &(tt->r)))return 0;
		if(!ReadFloat(fd, 1, &(tt->g)))return 0;
		if(!ReadFloat(fd, 1, &(tt->b)))return 0;
		
		tt++;
	}
	
	return 1;
}