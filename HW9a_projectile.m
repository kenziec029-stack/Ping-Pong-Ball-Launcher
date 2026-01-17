%%%%%%%%%%%%%%%%%%%%%
% Kenzie Coleman
% u1490880
% ME EN 1010 Lab Section 006
% HW9a
% Due 03/18
%%%%%%%%%%%%%%%%%%%%%
clear, clc
load d_vector.mat;
% TEST: [bestLaunchAngle] = LaunchAngle(dd, 3.2, 0.90)
% TEST: [bestLaunchAngle] = LaunchAngle(dd, 3.2, 1.05)
% TEST: [bestLaunchAngle] = LaunchAngle(dd, 3.2, 1.20)
%% 
load d_vector.mat; 
v0 = 3.2; 
xTarget = [0.90, 1.05, 1.20];
[bestLaunchAngle] = LaunchAngle(dd, v0, xTarget); 
for k = 1:length(xTarget)
    fprintf("To hit a target at %.2f m the launch angle should be %.2f degrees\n", xTarget(k), bestLaunchAngle(k))
end 
