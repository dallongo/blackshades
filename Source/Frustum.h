#ifndef FRUSTUM_H
#define FRUSTUM_H

/* The view frustum as its six bounding planes. Each plane is stored as
   ax + by + cz + d with a unit-length normal, which is what lets
   CubeInFrustum and SphereInFrustum decide visibility from one dot product
   per plane -- GetFrustum normalises on purpose, do not skip it. */
constexpr int frustum_planes = 6;
constexpr int plane_coeffs = 4;

class FRUSTUM {
	public:
		float frustum[frustum_planes][plane_coeffs];
		void GetFrustum();
		int CubeInFrustum(float, float, float, float);
		int SphereInFrustum(float, float, float, float);
};

#endif
