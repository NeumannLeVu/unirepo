// goal: classes and methods

#include <iostream>
#include <cassert>
#include <vector>
#include <cmath>

struct CPoint {
	long m_X;
	long m_Y;
	// ====================================================================

    // substract points: A - B
    // CPoint a - implicit argument
    CPoint substract ( const CPoint & other ) const { //const reference - nemeni danou referenci //const - making a new point, the old ones are not changed
        CPoint p = { m_X - other.m_X, m_Y - other.m_Y }; //implicit argument
        return p;

        // return { other.m_X - m_Y, other.m_y - m_Y }
    }

    long length_squared ( ) const { //distance of the point from beginning
        return m_X * m_X + m_Y * m_Y; // m_X ^ 2 is bit xor
    }
};

// difference between classes and struct
// class automatically not visibile of the variables (private), changeable

// fluent interface -> x.methodA().methodB()

class CCircle
{
	public:            
		CCircle & init ( const CPoint & center, long radius ) { //if: return type - CCircle... just a copy circle, not ready for recall, fix: CCircle& ready for recall //no const - we will change parameters 
            m_center.m_X = center.m_X; //if: center.m_X = center.m_X; - wrong - two diff var, fix: this->center=... 
            m_center.m_Y = center.m_Y; //if: center.m_X = center.m_X; - wrong - two diff var, fix: Circle::center=... 
            m_radSquared = radius * radius;

            //better adding points m_center = center
            return * this; //because it is pointer to ???? method
		}
		// ====================================================================
		CCircle change_center ( const CPoint & newCenter ) {
            m_center = newCenter;
            return * this;
		}
		// ====================================================================
		bool contains_point ( const CPoint & point ) const {
            long squareDistance = point.substract ( m_center ).length_squared ( );
            return  squareDistance <= m_radSquared;             
		}
		// ====================================================================
	private: //radius and middle point 
        CPoint m_center;
        long m_radSquared; //aby se nemuselo furt umocnoval

};

struct CTriangle {
	static bool isValid ( CPoint, CPoint, CPoint ) { //static if we will not work with objects
		return false;
	}
	// ====================================================================
};

int main ( void )
{
	std::vector<CPoint> points = {{5,5}, {3,3}, {1,1}, {-6,-3}, {-2,2},
					   			  {3,1}, {-3,3}, {3,-4}, {-6,-5}, {1,2}};
	CCircle circle;
	assert ( circle.init({15,15}, 5).change_center({-2,-2}).contains_point({-2,-2}) ); //returned as copy

	assert ( ! circle.contains_point({15,15}) );

	size_t counter = 0;
	for ( CPoint & point : points )
		counter += circle.contains_point(point);
	
	assert ( counter == 5 );

	
	// // Pro spusteni tohoto testu pouze odkomentujte tuto sekci
    // // check const in methods, arguments
	// auto const_test = [](const CCircle & circle, const std::vector<CPoint> & points){
	// 	size_t counter = 0;
	// 	for ( const CPoint & point : points )
	// 		counter += circle.contains_point(point);
	// 	return counter;
	// };
	// assert ( const_test(circle, points) == 5 );
	
    // alternative: const CCircle & constCircle = circle;, change counter for const 

	
	// assert ( ! CTriangle::valid_triangle(points[0], points[1], points[2]) );
	// assert ( ! CTriangle::valid_triangle(points[4], points[9], {-8,2})    );
	// assert ( ! CTriangle::valid_triangle(points[1], points[5], {3,-5})    );
	// assert ( ! CTriangle::valid_triangle(points[0], points[1], points[2]) );
	// assert ( ! CTriangle::valid_triangle(points[0], points[0], points[0]) );
	// assert ( ! CTriangle::valid_triangle(points[0], points[0], points[1]) );
	
	// assert (   CTriangle::valid_triangle(points[0], points[2], points[4]) );
	// assert (   CTriangle::valid_triangle(points[0], points[1], points[4]) );
	// assert (   CTriangle::valid_triangle(points[0], points[1], points[3]) );
	// assert (   CTriangle::valid_triangle(points[0], points[1], points[5]) );
	// assert (   CTriangle::valid_triangle(points[0], points[1], points[6]) );
	// assert (   CTriangle::valid_triangle(points[0], points[1], points[7]) );
	// assert (   CTriangle::valid_triangle(points[0], points[1], points[8]) );
	// assert (   CTriangle::valid_triangle(points[0], points[1], points[9]) );
	return 0;
}
