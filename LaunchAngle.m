function [bestLaunchAngle] = LaunchAngle(dd, velCoeffs, xTarget)
%LaunchAngle uses a vector approach to compute the steep launch angle
%required to hit a target at a specified distance. thetaL is the steep
%launch angle required to hit a target at xTarget and is an angle between
%the range and 90 degrees
for k = 1:length(xTarget)
[range, rangeAngle] = ProjectileRange2(dd, velCoeffs);
thetaL = linspace(rangeAngle, 90, 1000); 
[xLand] = LandingDistance(dd, velCoeffs, thetaL);
absDiff = abs(xLand - xTarget(k)); 
[minAbsDiff, minAbsDiffIndex] = min(absDiff);  
bestLaunchAngle(k) = thetaL(minAbsDiffIndex); 
end 
end
%Kenzie Coleman u1490880