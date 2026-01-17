function [v0x, v0y] = InitialVelocityComponents(v0, thetaL);
%InitialVeloctiyComponents Summary of this function goes here
%   Detailed explanation goes here
v0x = v0.*cosd(thetaL);
v0y = v0.*sind(thetaL);
% Kenzie Coleman, u1490880, MEEN 1010, HW2b
end