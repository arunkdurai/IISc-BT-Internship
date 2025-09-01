function data_acquisition_gui_with_real_time()
    % Create a figure window
    fig = uifigure('Name', 'Data Acquisition Control', 'Position', [100, 100, 400, 300]);
    
    % Add Start and Stop buttons
    btnStart = uibutton(fig, 'Text', 'Start', 'Position', [100, 200, 100, 50], ...
                        'ButtonPushedFcn', @(btn, event) startAcquisition(fig));
    btnStop = uibutton(fig, 'Text', 'Stop', 'Position', [200, 200, 100, 50], ...
                       'ButtonPushedFcn', @(btn, event) stopAcquisition(fig));
    
    % Add a label to display the status
    lblStatus = uilabel(fig, 'Text', 'Status: Ready', 'Position', [100, 150, 200, 30], ...
                        'HorizontalAlignment', 'center');
    
    % Initialize user data
    fig.UserData.serialPort = [];
    fig.UserData.fileID = [];
    fig.UserData.isAcquiring = false;
    fig.UserData.lblStatus = lblStatus;

    % Attempt to connect to the serial port
    try
        fig.UserData.serialPort = serialport('COM7', 115200);  % Replace 'COM5' with the actual port
        configureTerminator(fig.UserData.serialPort, "LF");
        disp('Serial connection established.');
    catch ME
        uialert(fig, sprintf('Serial connection error: %s', ME.message), 'Error');
        disp('Serial connection failed.');
    end
end

function startAcquisition(fig)
    if ~fig.UserData.isAcquiring
        fig.UserData.isAcquiring = true;
        fig.UserData.lblStatus.Text = 'Status: Acquiring';
        disp('Data acquisition started.');

        % Open a new file for saving serial data
        fig.UserData.fileID = fopen('Arun_vwm.txt', 'w');
        
        % Start acquisition loop in a new thread
        t = timer('ExecutionMode', 'fixedRate', 'Period', 0.1, ...
                  'TimerFcn', @(~,~) readSerialData(fig));
        fig.UserData.timer = t;
        start(t);
    else
        disp('Already acquiring data.');
    end
end

function stopAcquisition(fig)
    if fig.UserData.isAcquiring
        fig.UserData.isAcquiring = false;
        fig.UserData.lblStatus.Text = 'Status: Stopped';
        disp('Data acquisition stopped.');

        % Stop the timer
        stop(fig.UserData.timer);
        delete(fig.UserData.timer);

        % Close the file
        if ~isempty(fig.UserData.fileID)
            fclose(fig.UserData.fileID);
            disp('Data saved');
        end
    else
        disp('Data acquisition is not running.');
    end
end

function readSerialData(fig)
    try
        % Read data from serial port
        if fig.UserData.serialPort.NumBytesAvailable > 0
            serialLine = readline(fig.UserData.serialPort);  % Read one line
            currentTime = datetime('now', 'Format', 'yyyy-MM-dd HH:mm:ss.SSS');  % Current time
            timestampedLine = sprintf('%s, %s', currentTime, serialLine);  % Add timestamp
            
            fprintf('%s\n', timestampedLine);  % Print to console
            fprintf(fig.UserData.fileID, '%s\n', timestampedLine);  % Save to file
        end
    catch ME
        disp(['Error during data reading: ', ME.message]);
        stopAcquisition(fig);
    end
end
