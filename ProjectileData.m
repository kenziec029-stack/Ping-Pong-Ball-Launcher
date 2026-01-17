function [thetaL_exp, aveXLandExp] = ProjectileData(filename)
%ProjectileData imports and averages experimental projectile data, which is
%then overloaded to generate a plot of landing distance versus launch
%angles when the function is called with no outputs assigned
data = readmatrix(filename);
thetaL_exp = data(:, 1); 
xLand_exp = data(:, 2:end); 
aveXLandExp = mean(xLand_exp, 2); 
if nargout == 0 
    plot (thetaL_exp, aveXLandExp, 'o');
    title ("Ping Pong Ball Projectile Data"); 
    xlabel ("Launch Angle [deg]");
    ylabel ("Horizontal Distance Traveled [m]");
end
%Kenzie Coleman u1490880
end