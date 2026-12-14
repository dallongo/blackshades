#include <cmath>
#include <GL/gl.h>

#include "Frustum.h"

/* Each plane is the w column of the clip matrix plus or minus one of the
   x/y/z columns -- GL stores matrices column-major, so a column is every
   fourth float starting at that axis index. right = w - x, left = w + x,
   bottom = w + y, top = w - y, far = w - z, near = w + z. */
static const int plane_axis[frustum_planes] = {0, 0, 1, 1, 2, 2};
static const float plane_sign[frustum_planes] = {-1.f, 1.f, 1.f, -1.f, -1.f, 1.f};

void FRUSTUM::
	GetFrustum() {
	float projmatrix[16];
	float mvmatrix[16];
	float clip[16];
	
	glGetFloatv(GL_PROJECTION_MATRIX, projmatrix);
	glGetFloatv(GL_MODELVIEW_MATRIX, mvmatrix);
	
	// Combine the matrices. GL stores them column-major, so row r of the
	// product reads mvmatrix[4r..4r+3] against stride-4 columns of projmatrix.
	for(int r=0; r<4; r++) {
		for(int c=0; c<4; c++) {
			clip[r*4+c] = mvmatrix[4*r] * projmatrix[c]
			            + mvmatrix[4*r+1] * projmatrix[4+c]
			            + mvmatrix[4*r+2] * projmatrix[8+c]
			            + mvmatrix[4*r+3] * projmatrix[12+c];
		}
	}
	
	for(int p=0; p<frustum_planes; p++) {
		const float sign = plane_sign[p];
		const int axis = plane_axis[p];
		
		for(int c=0; c<plane_coeffs; c++)
			frustum[p][c] = clip[3+4*c] + sign * clip[axis+4*c];
		
		/* Normalise so the dot product in the visibility tests below is a real
		   distance in eye units. */
		float t = std::sqrt(frustum[p][0]*frustum[p][0]
		                    + frustum[p][1]*frustum[p][1]
		                    + frustum[p][2]*frustum[p][2]);
		for(int c=0; c<plane_coeffs; c++)
			frustum[p][c] /= t;
	}
}

int FRUSTUM::
	CubeInFrustum(float x, float y, float z, float size) {
	int c2;
	
	/* The eight corners are (x±size, y±size, z±size), so the corner furthest
	   into a plane sits reach further in than the centre's own distance, where
	   reach is the half-extent times the sum of the normal's absolute
	   components. */
	float half = std::fabs(size);
	
	c2 = 0;
	for(int i=0; i<frustum_planes; i++) {
		float dist = frustum[i][0] * x + frustum[i][1] * y + frustum[i][2] * z + frustum[i][3];
		float reach = half * (std::fabs(frustum[i][0]) + std::fabs(frustum[i][1]) + std::fabs(frustum[i][2]));
		
		/* Written as a negated > rather than <= so a NaN behaves the way it did
		   when each corner was tested on its own: not in front, so culled. */
		if(!(dist + reach > 0))
			return 0;
		if(dist - reach > 0)
			c2++;
	}
	if(c2>=frustum_planes)
		return 2;
	else
		return 1;
}


int FRUSTUM::
	SphereInFrustum(float x, float y, float z, float radius) {
	int  c2;

	c2 = 0;	
	for(int i=0; i<frustum_planes; i++) {
		if(frustum[i][0] * x + frustum[i][1] * y + frustum[i][2] * z + frustum[i][3] > -1*radius)
			c2++;
		else
			return 0;
	}
	if(c2>=frustum_planes)
		return 2;
	else
		return 1;
}
