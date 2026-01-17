function [thetaS] = ThetaServo(H, thetaL, params)
%ThetaServo will compute the servo angle that will get us the launch angle 
theta2 = thetaL + params(3); 
[theta4] = ThetaFour(H, theta2); 
thetaS = (theta4 + params(1))./(1 - params(2));
%Kenzie Coleman u1490880
end