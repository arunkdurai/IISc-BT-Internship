function result=Hb_HbO_data(data_corrected) % input baseleine corrected data, o/p: hb and hbo plots for 4 channes
%data_corrected=data_corrected+.5;
result={};
[rowSize, columnSize]=size(data_corrected);


%% Creating zero matrix for storing optocal densities
odData=zeros(size(data_corrected));


%% Calculating OD:
for i=1:rowSize-1
    for j=1:columnSize
        odData(i,j)=-log10(data_corrected(i+1,j)/(data_corrected(i,j)));
     
    end
end


%% Calculating HB and HBO concentration

sc1_hb_hbO=zeros(length(odData),2);
sc2_hb_hbO=zeros(length(odData),2);
lc1_hb_hbO=zeros(length(odData),2);
lc2_hb_hbO=zeros(length(odData),2);

for i=1:length(odData)
       %for short channel-1:
        c=real_time_mbl(odData(i,1),odData(i,5),.5); % (740 nm  ,850 nmm data,souce-detector distance in cm)
        sc1_hb_hbO(i,1)=c(1);
        sc1_hb_hbO(i,2)=c(2);

%for short channel-2:
        c=real_time_mbl(odData(i,2),odData(i,6),1); % (740 nm  ,850 nmm data,souce-detector distance in cm)
        sc2_hb_hbO(i,1)=c(1);
        sc2_hb_hbO(i,2)=c(2);


%for long channel-1:
        c=real_time_mbl(odData(i,3),odData(i,7),2.4); % (740 nm  ,850 nmm data,souce-detector distance)
        lc1_hb_hbO(i,1)=c(1);
        lc1_hb_hbO(i,2)=c(2);

%for long channel-2:
        c=real_time_mbl(odData(i,4),odData(i,8),2.9); % (740 nm  ,850 nmm data,souce-detector distance)
        lc2_hb_hbO(i,1)=c(1);
        lc2_hb_hbO(i,2)=c(2);


        result={sc1_hb_hbO,sc2_hb_hbO,lc1_hb_hbO,lc2_hb_hbO};

end

