function [SSE] = CompareProjectileData(velCoeffs, dd, thetaL_exp, xLandExp)
%CompareProjectileData will use the SumOfSquared Errors to write a new
%function that returns the SSE for the projectile data specifically
[xLand] = LandingDistance(dd, velCoeffs, thetaL_exp); 
[SSE] = SumOfSquaredErrors(xLandExp, xLand); 
end