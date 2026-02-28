#include "Collision.h"

int Clock_Direction(double x1, double y1, double x2, double y2, double x3, double y3){
	double dx1, dy1, dx2, dy2;
	int cl_d = 0;

	dx1 = x2 - x1;
	dy1 = y2 - y1;
	dx2 = x3 - x1;
	dy2 = y3 - y1;

	if( (dx1 * dy2) > (dx2 * dy1)){
		cl_d = -1;
	}
	else if( (dx1 * dy2) < (dx2 * dy1)){
		cl_d = 1;
	}
	return cl_d;
}

bool Collision(CMover *a, CMover *b){
	if(a!=0 && b!=0){
		double a1x, a1y, a2x,a2y, b1x, b1y, b2x, b2y;
		a1x = a->X;
		a1y = a->Y;
		a2x = a->X ;//+ a->VX;
		a2y = a->Y ;//+ a->VY;
		b1x = b->X + b->L + a->L;
		b1y = b->Y + b->T + a->T;
		b2x = b->X + b->R + a->R;
		b2y = b->Y + b->B + a->B;

		//Œğ·”»’èi‚·‚è”²‚¯–h~j
		if( (Clock_Direction(a1x, a1y, a2x, a2y, b1x, b1y)
				*Clock_Direction(a1x, a1y, a2x, a2y, b2x, b2y) < 0
	   
		  && Clock_Direction(b1x, b1y, b2x, b2y, a1x, a2y)
		    *Clock_Direction(b1x, b1y, b2x, b2y, a2x, a2y) < 0)
	
		 || (Clock_Direction(a1x, a1y, a2x, a2y, b2x, b1y)
				*Clock_Direction(a1x, a1y, a2x, a2y, b1x, b2y) < 0

		  && Clock_Direction(b2x, b1y, b1x, b2y, a1x, a1y)
				*Clock_Direction(b2x, b1y, b1x, b2y, a2x, a2y) < 0))
		{
			return true;
		}
	//’Êí”»’è
		//else if(Hit(a, b)){
		//	return true;
		//}
	}
	return false;
}