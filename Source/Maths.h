#ifndef _MATHS_H_
#define _MATHS_H_


/**> HEADER FILES <**/
#include <cmath>

/* Vector and ray math. XYZ is the 3-float vector behind every world
   position in the game. */

class XYZ{
	public:
		float x;
		float y;
		float z;
		// Default leaves the components alone on purpose
		XYZ() {}
		XYZ(float px, float py, float pz);
		XYZ operator+(const XYZ& add) const;
		XYZ operator-(const XYZ& add) const;
		XYZ operator*(float mul) const;
		XYZ operator/(float div) const;
		void operator+=(const XYZ& add);
		void operator-=(const XYZ& add);
		void operator*=(float mul);
		void operator/=(float div);
		void operator=(float set);
		bool operator==(const XYZ& cmp) const;
};

inline XYZ::XYZ(float px, float py, float pz) : x(px), y(py), z(pz) {}

inline XYZ XYZ::operator+(const XYZ& add) const{
	return XYZ(x+add.x, y+add.y, z+add.z);
}

inline XYZ XYZ::operator-(const XYZ& add) const{
	return XYZ(x-add.x, y-add.y, z-add.z);
}

inline XYZ XYZ::operator*(float mul) const{
	return XYZ(x*mul, y*mul, z*mul);
}

inline XYZ XYZ::operator/(float div) const{
	return XYZ(x/div, y/div, z/div);
}

inline void XYZ::operator+=(const XYZ& add){
	x+=add.x;
	y+=add.y;
	z+=add.z;
}

inline void XYZ::operator-=(const XYZ& add){
	x=x-add.x;
	y=y-add.y;
	z=z-add.z;
}

inline void XYZ::operator*=(float mul){
	x=x*mul;
	y=y*mul;
	z=z*mul;
}

inline void XYZ::operator/=(float div){
	x=x/div;
	y=y/div;
	z=z/div;
}

inline void XYZ::operator=(float set){
	x=set;
	y=set;
	z=set;
}

inline bool XYZ::operator==(const XYZ& cmp) const{
	if(x==cmp.x&&y==cmp.y&&z==cmp.z)return 1;
	return 0;
}

void CrossProduct(XYZ P, XYZ Q, XYZ *V);
void Normalise(XYZ *vectory);
inline float fast_sqrt(float arg){
	return std::sqrt(arg);
}
float LineFacetd(XYZ p1,XYZ p2,XYZ pa,XYZ pb,XYZ pc,XYZ n, XYZ *p);
void ReflectVector(XYZ *vel, XYZ *n);
XYZ DoRotation(XYZ thePoint, float xang, float yang, float zang);
inline float findDistance(XYZ point1, XYZ point2){
	return(fast_sqrt((point1.x-point2.x)*(point1.x-point2.x)+(point1.y-point2.y)*(point1.y-point2.y)+(point1.z-point2.z)*(point1.z-point2.z)));
}
/* Both of these return the *squared* length/distance -- they skip the sqrt
   so comparisons against a squared threshold stay cheap. */
inline float findLengthfast(XYZ point1){
	return((point1.x)*(point1.x)+(point1.y)*(point1.y)+(point1.z)*(point1.z));
}
inline float findDistancefast(XYZ point1, XYZ point2){
	return((point1.x-point2.x)*(point1.x-point2.x)+(point1.y-point2.y)*(point1.y-point2.y)+(point1.z-point2.z)*(point1.z-point2.z));
}
inline float dotproduct(XYZ point1, XYZ point2){
	return(point1.x*point2.x+point1.y*point2.y+point1.z*point2.z);
}
bool sphere_line_intersection (
    float x1, float y1 , float z1,
    float x2, float y2 , float z2,
    float x3, float y3 , float z3, float r );

#endif
