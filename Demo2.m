%%Kenzie Coleman Emma Weber
%%Lab 10 Demo 2 Team 6.08 Robot 13 
%%section 006 

%% General 
clear, clc
projectileFilename = 'Robot13_Team6.08_ProjectileData.xlsx'; 
load d_vector.mat;
xTarget = [0.5, 0.65, 0.80, 0.95]; 
%xTarget = [0.55, 0.70, 0.85, 1.00]; 
linkageFilename = "Robot13_Team6.08_LinkageData.xlsx";
load L_vector.mat;
load H_vector.mat; 

%% Linkage 
%reads data from file and makes calculations
[thetaS_exp, thetaL_exp] = LinkageData(linkageFilename); 
CompLinkData = @CompareLinkageData; 
[optimal_params, SSE] = fminsearch(CompLinkData, [10.0, 0.04, 27.7], [], L, thetaS_exp, thetaL_exp); 

%plots data on the same plot for comparison
figure; 
LinkageData(linkageFilename); 
hold on
ThetaLaunch(L, thetaS_exp, optimal_params);
str = sprintf("alpha = %.2f degrees \nbeta = %.4f \nthetaL0 = %.2f degrees \nSSE = %.4f \n", optimal_params(1), optimal_params(2), optimal_params(3), SSE); 
text(20, 75, str); 

thetaL = [47, 54, 61, 68]; 
%thetaL2 = [45, 51, 57, 63];
[thetaS] = ThetaServo(H, thetaL, optimal_params); 
for k = 1:length(thetaS)
    fprintf("Use a servo angle of %.2f degrees to acheive a launch angle of %.2f degrees\n", thetaS(k), thetaL(k)); 
end 

%% Projectile
load Robot13_Team6.08_DistanceData_combined.mat;
[thetaLaunchData] = ThetaLaunch(L, thetaServoData, optimal_params);
writematrix([thetaLaunchData',xLandData'],'Robot13_Team6.08_ProjectileData.xlsx');

[thetaL_exp, aveXLandExp] = ProjectileData(projectileFilename); 
compProj = @CompareProjectileData; 
[best_velCoeffs, minSSE] = fminsearch(compProj, [3.2, 0], [], dd, thetaL_exp, aveXLandExp); 

%plot here, looks like downward parabola
figure 
ProjectileData(projectileFilename); 
hold on
LandingDistance(dd, best_velCoeffs, thetaL_exp);  
str = sprintf("The SSE is %.4f for kappa = %.2f m/s and lambda = %.4f ", minSSE, best_velCoeffs);
text(52, 0.47, str); 

%calculates the best launch values with optimal calculations
[bestLaunchAngle] = LaunchAngle(dd, best_velCoeffs, xTarget); 
for k = 1:length(xTarget)
    fprintf("To hit a target at %.2f m the launch angle should be %.2f degrees\n", xTarget(k), bestLaunchAngle(k))
end 

%% Targeting 
[steepLaunchAngle] = LaunchAngle(dd, best_velCoeffs, xTarget); 
[thetaS] = ThetaServo(H, steepLaunchAngle, optimal_params);
for k = 1:length(thetaS)
    fprintf("Distance: %.2f m, Launch Angle: %.2f degree, Servo Angle: %.2f degree\n", xTarget(k), steepLaunchAngle(k), thetaS(k)); 
end 
