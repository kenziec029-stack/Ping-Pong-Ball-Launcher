function [thetaL] = ThetaLaunch(L, thetaS, params)
%ThetaLaunch will compute the launch angle knowing thetaS for the fourbar
%linkage on our cannon
alpha = params(1); 
beta = params(2);
thetaL0 = params(3);

%compute thetaSC
thetaSC = alpha + beta*thetaS;

%compute theta2
theta2 = 180 - thetaS + thetaSC; 

%compute theta4 by calling ThetaFour func
[theta4] = ThetaFour(L,theta2);

%compute thetaL
thetaL = 180 - theta4 - thetaL0;

if nargout == 0
    plot(thetaS, thetaL); 
    title ("Cannon Fourbar Kinematics");
    xlabel ("Servomotor Angle [deg]");
    ylabel ("Launch Angle [deg]");
end 

end