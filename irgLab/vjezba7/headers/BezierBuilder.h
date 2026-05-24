#pragma once

#include "Curve.h"

class BezierBuilder {
private:
	int divs;
	std::vector<int> compute_factors(int n);
public:
	BezierBuilder(int divs);
	Curve* makeInterpolationCurve(std::vector<glm::vec3>& points);
	Curve* makeApproximationCurve(std::vector<glm::vec3>& points, glm::vec3* color=nullptr);
	Curve* getControlPolygon(std::vector<glm::vec3> points);
};