#include "pad_utils.h"

#define DEG_TO_RAD 57.2958

void AddArc(TPolyLine &line,double Cx,double Cy,double R,double phistart,double phistop){
    int np=(int)ceil(fabs(phistop-phistart)/ARC_MAX_DPHI);
    double dphi=(phistop-phistart)/np;
    for(int i=0;i<=np;i++){
        double PHI=(phistart+i*dphi)/DEG_TO_RAD;
        double NEWX=Cx+R*cos(PHI);
        double NEWY=Cy+R*sin(PHI);
        line.SetNextPoint(NEWX,NEWY);
    }
}

void AddRadialSegment(TPolyLine &line, double Rstart,double Rstop,double phi){
	double PHI=phi/DEG_TO_RAD;
	double NEWX=Rstart*cos(PHI);
	double NEWY=Rstart*sin(PHI);
	line.SetNextPoint(NEWX,NEWY);
	NEWX=Rstop*cos(PHI);
	NEWY=Rstop*sin(PHI);
	line.SetNextPoint(NEWX,NEWY);
}

void AddPoint(TPolyLine &line,double R,double phi){
	double PHI=phi/DEG_TO_RAD;
	double NEWX=R*cos(PHI);
	double NEWY=R*sin(PHI);
	line.SetNextPoint(NEWX,NEWY);
}

void AddPointCartesian(TPolyLine &line,double X,double Y){
    line.SetNextPoint(X,Y);
}

void GenerateRing(TPolyLine &line,double thetac,double dtheta,double phic,double dphi){
    AddRadialSegment(line,thetac-dtheta,thetac+dtheta,phic-dphi);
    AddArc(line,0,0,thetac+dtheta,phic-dphi,phic+dphi);
    AddRadialSegment(line,thetac+dtheta,thetac-dtheta,phic+dphi);
    AddArc(line,0,0,thetac-dtheta,phic+dphi,phic-dphi);
//     return res;
}

void GenerateTrapeze(TPolyLine &line,double thetamin,double dtheta,double phiaxis,double dphi){
    AddRadialSegment(line,thetamin,thetamin+dtheta,phiaxis);
    double factor=1./cos(dphi/DEG_TO_RAD);
    AddRadialSegment(line,factor*(thetamin+dtheta),factor*thetamin,phiaxis+dphi);
    AddPoint(line,thetamin,phiaxis);
}

void GenerateRect(TPolyLine &line,double cx,double cy,double dx,double dy){
    AddPointCartesian(line,cx-dx,cy-dy);
    AddPointCartesian(line,cx-dx,cy+dy);
    AddPointCartesian(line,cx+dx,cy+dy);
    AddPointCartesian(line,cx+dx,cy-dy);
    AddPointCartesian(line,cx-dx,cy-dy);
}
