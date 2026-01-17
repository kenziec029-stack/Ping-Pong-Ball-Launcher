function [range, rangeAngle] = ProjectileRange2(dd, velCoeffs)
%ProjectileRange2 calculates range, the max achievable horizontal distance
%and rangeAngle, the angle that yields the max horizontal distance

% create a vector of launch angle values from 0 to 90
thetaL = [0:0.01:90];

% call landing distance to get vector of corresponding xLand values
[xLand] = LandingDistance(dd, velCoeffs, thetaL);

% call max function to get the max xLand value (range) and the index
% (element number) of the maximum value 
[range, rangeIndex] = max(xLand);

% use indexing to get the rangeAngle (use the index number to index the
% rangeAngle out of the thetaL vector
rangeAngle = thetaL(rangeIndex); 

end