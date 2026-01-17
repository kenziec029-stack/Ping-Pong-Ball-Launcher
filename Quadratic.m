function [root] = Quadratic(a, b, c, plusOrMinus);
%Quadratic Summary of this function goes here
%   a, b, c are the coefficents of a quadratic equation, plusOrMinus is a
%   multiplier that selects the + or - in the quadratic formula, root is a
%   single root of the quadratic equation
if (b.^2 - (4.*a.*c)>= 0);
root = (-b + plusOrMinus.*sqrt(b.^2-(4.*a.*c)))./(2.*a);
else 
    error ("The coefficents yield a complex root.")
    
%Kenzie Coleman, u1490880, MEEN 1010, HW2b
end