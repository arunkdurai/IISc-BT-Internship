data = readmatrix("breathing_trial1.txt");
data = data(:,3:14);
d=[data(:,1)-data(:,9),data(:,2)-data(:,10),data(:,3)-data(:,11),data(:,4)-data(:,12),data(:,5)-data(:,9),data(:,6)-data(:,10),data(:,7)-data(:,11),data(:,8)-data(:,12)];
d = d(:, [5,1,6,2,7,3,8,4]);
e = [3.32,1.99;3.85,1.57];
e_inv = inv(e);
% I0_740 = d(1, 1);  % First intensity value for 740 nm
% I0_880 = d(1, 2);  % First intensity value for 880 nm
od=ones(size(d));
[r,c]=size(d);
for i=1:r-1
    for j=1:c
        od(i,j)=log10((1+d(i,j))/(0.5+d(i+1,j)));
    end
end
od=abs(od);
conc = zeros(r, 8);
for idx = 1:4
    % Extract the OD values for the current pair of columns
    current_od = od(:, [2*idx-1, 2*idx]);  % Columns 1-2, 3-4, 5-6, 7-8
    
    % Calculate the concentration by multiplying with e_inv
    current_conc = e_inv * current_od';  % Transpose OD to match the multiplication
    
    % Store the calculated concentration into the corresponding columns of 'conc'
    conc(:, 2*idx-1:2*idx) = current_conc';  % Transpose back for correct dimension
end
count_rows=height(conc);
t=0:120/(count_rows-1):120;
s=10;
figure;
hold on;
plot(t,movmean(conc(:,1),s),'r');
plot(t,movmean(conc(:,2),s),'b');
legend('HbO','Hb')