%%%%%%%%%%%%%%%%%%%%%
% Kenzie Coleman
% u1490880
% ME EN 1010 Lab Section 006
% HW9b
% Due 03/20
%%%%%%%%%%%%%%%%%%%%%
clear, clc
%% problem 2
load d_vector.mat; 
v0 = 2.9; 
[thetaL_exp, xLandExp] = ProjectileData('HW7_ProjectileData.xlsx'); 
[SSE] = CompareProjectileData(v0, dd, thetaL_exp, xLandExp)

%% problem 3/4
load d_vector.mat; 
[thetaL_exp, aveXLandExp] = ProjectileData('HW7_ProjectileData.xlsx'); 
compProj = @CompareProjectileData; 
[best_v0, bestSSE] = fminbnd(compProj, 0, 5, [], dd, thetaL_exp, xLandExp) 

figure 
ProjectileData('HW7_ProjectileData.xlsx'); 
hold on
LandingDistance(dd, best_v0, thetaL_exp); 
legend("experiment", "theory"); 
str = sprintf("The SSE is %.4f for an intital velocity of %.2f m/s", bestSSE, best_v0);
text(50, 0.4, str); 