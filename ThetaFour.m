function [theta4] = ThetaFour(L,theta2)
%ThetaFour this function will compute theta4 knowing theta2 for the fourbar
%linkage on our cannon
plusOrMinus = -1;
%compute K values 
K1 = L(1)/L(2);
K2 = L(1)/L(4);
K3 = ((L(1)^2)+(L(2)^2)-(L(3)^2)+(L(4)^2))/(2*L(2)*L(4));

%compute ABC coefficents 
a = cosd(theta2) - K1 - (K2*cosd(theta2)) + K3;
b = -2*sind(theta2);
c = K1 - (K2 + 1)*cosd(theta2) + K3;

%compute theta4 by calling Quad function 
[root] = Quadratic(a, b, c, plusOrMinus);
theta4 = 2*atand(root);

%Kenzie Coleman, u1490880, MEEN 1010, HW5a
end