function [xLand] = LandingDistance(dd, velCoeffs, thetaL)
%LandingDistance computes landing distance, the horizontal distance
%traveled by the projectile. we will be using functions from previous
%assignments to calulcate xLand
g = 9.81;
[x0, y0] = InitialCoords(dd, thetaL);
kappa = velCoeffs(1);
lambda = velCoeffs(2); 
v0 = kappa + lambda*thetaL; 
[v0x, v0y] = InitialVelocityComponents(v0, thetaL);
[root] = Quadratic((-0.5*g), v0y, y0, -1);
xLand = x0 + (v0x.*root);
if nargout == 0 
    plot (thetaL, xLand); 
    title ("Ping Pong Projectile Data");
    xlabel ("Launch Angle [deg]");
    ylabel ("Horizontal Distance Traveled [m]");
end 
    %Kenzie Coleman, u1490880, MEEN 1010, HW3a
end