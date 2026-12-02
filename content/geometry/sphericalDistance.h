/**
 * Author: Ulf Lundstrom
 * Date: 2009-04-07
 * License: CC0
 * Source: My geometric reasoning
 * Description: Great-circle distance on a sphere of radius radius between two
 *  points given by azimuthal angle f ($\phi$, longitude, from the x-axis) and
 *  polar angle t ($\theta$, from the +z axis: 0 = north pole, so
 *  $\theta = \pi/2 -$ latitude). All angles in radians. If you already have
 *  cartesian unit vectors, use only the last two rows with d = chord length.
 * Usage: double d = sphericalDistance(lon1, M_PI/2 - lat1, lon2, M_PI/2 - lat2, R);
 * Status: tested on kattis:airlinehub
 */
#pragma once

double sphericalDistance(double f1, double t1,
		double f2, double t2, double radius) {
	double dx = sin(t2)*cos(f2) - sin(t1)*cos(f1);
	double dy = sin(t2)*sin(f2) - sin(t1)*sin(f1);
	double dz = cos(t2) - cos(t1);
	double d = sqrt(dx*dx + dy*dy + dz*dz);
	return radius*2*asin(d/2);
}
