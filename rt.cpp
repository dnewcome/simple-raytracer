#include <iostream>
#include <fstream>
#include <math.h>

using namespace std;

int map_point(int, int, float, float, float);

int main()
{

   ofstream outobj;
   outobj.open ("sphere.raw", ios::out | ios::binary);
 
   unsigned char image[256][256] = {0};
   int i,j;
   float znot;
	float p1, q1, p2, q2;
	cout << "enter p1 ";
	cin >> p1;
	cout << '\n' << "enter q1 ";
	cin >> q1;
	cout << '\n' << "enter p2 ";
	cin >> p2;
	cout << '\n' << "enter q2 ";
	cin >> q2;
	cout << '\n' << "enter z0 ";
	cin >> znot;

   for(i=-127; i<128; i++) 
   {
      for(j=-127; j<128; j++) 
	  {
		  image[i+127][j+127] = map_point(i, j, znot, p1, q1) + map_point(i, j, znot, p2, q2);
		  
      }
   }


   for(i=0; i<256; i++) {    
   for(j=0; j<256; j++) {
		outobj << image[i][j];
      }
   }

   outobj.close();
 
   return 0;
}

int map_point(int x, int y, float znot, float p1, float q1)
{
	float pi = 3.14;
	float x1, y1;
	float lambda = 1;
	float X, Y, Z, Z1, Z2;
	float r = 3;
	float a, b, c;
	float n1, n2, n3;
	float b11, b12, b13;
	float nmag, b1mag;
	float costhetas;
	
	x1 = static_cast<float>(x)/127;
	y1 = static_cast<float>(y)/127;
	a = (x1*x1)*(1/(lambda*lambda))+((y1*y1)*(1/(lambda*lambda)))+1;
	b = ((-2*(x1*x1))*(1/lambda))-((2*(y1*y1))*(1/lambda))-(2*znot);
	c = (x1*x1)+(y1*y1)+(znot*znot)-(r*r);

	if (((b*b)-(4*a*c)) < 0)
	{	
		return 32;
	}
	else
	{
		Z1 = (-b+sqrt(b*b-4*a*c))/(2*a);
		Z2 = (-b-sqrt(b*b-4*a*c))/(2*a);

		if (Z1 <= Z2)
			Z = Z1;
		else 
			Z = Z2;

		X = (-x1*(Z-lambda))/lambda;
		Y = (-y1*(Z-lambda))/lambda;

        nmag = sqrt(X*X+Y*Y+(Z-znot)*(Z-znot));
		n1 = X/nmag;
		n2 = Y/nmag;
		n3 = (Z - znot)/nmag;

		b1mag = sqrt(p1*p1+q1*q1+1);
		b11 = (-p1)/b1mag;
		b12 = (-q1)/b1mag;
		b13 = -1/b1mag;

		costhetas = (n1*b11+n2*b12+n3*b13); //255 = normalization factor

		if (costhetas > 0)
			return static_cast<int>(costhetas*127);
		else 
			return 0;
	}
}
