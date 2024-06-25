#ifndef _PADUTILS
#define _PADUTILS


#include <TPolyLine.h>

#define ARC_MAX_DPHI 3.

void AddArc(TPolyLine &line,double Cx,double Cy,double R,double phistart,double phistop);

void AddRadialSegment(TPolyLine &line, double Rstart,double Rstop,double phi);

void AddPoint(TPolyLine &line,double R,double phi);

void AddPointCartesian(TPolyLine &line,double X,double Y);

void GenerateRing(TPolyLine &line,double thetac,double dtheta,double phic,double dphi);

void GenerateTrapeze(TPolyLine &line,double thetamin,double dtheta,double phiaxis,double dphi);

void GenerateRect(TPolyLine &line,double cx,double cy,double dx,double dy);

#endif
