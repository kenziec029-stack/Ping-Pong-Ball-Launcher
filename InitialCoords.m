function [x0, y0] = InitialCoords(dd, thetaL);
%InitialCoords Summary of this function goes here
%   Detailed explanation goes here
x0 = dd(2).*cosd(thetaL);
y0 = dd(1)+dd(2).*sind(thetaL);
% Kenzie Coleman, u1490880, ME EN 1010, HW2b
end