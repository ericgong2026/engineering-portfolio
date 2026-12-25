% Shows which frequencies the motors shake the IMU at.
% Usage in MATLAB:  spectrum('pwm0.csv', 'pwm110.csv')
% Each file is one recording from vibration_logger.ino. Needs no toolboxes.
function peaks = spectrum(varargin)
  fs = 1000;                       % samples per second, set in the logger
  peaks = zeros(1, nargin);
  names = {};
  figure; hold on
  for k = 1:nargin
    d = readLog(varargin{k});
    az = d(:, 4) - mean(d(:, 4));  % vertical shaking in g, gravity removed
    n = numel(az);
    w = 0.5 - 0.5 * cos(2 * pi * (0:n-1)' / n);   % Hann window
    A = 2 * abs(fft(az .* w)) / sum(w);           % amplitude in g
    f = (0:n-1)' * fs / n;
    keep = f >= 5 & f < fs / 2;
    f = f(keep); A = A(keep);
    [top, i] = max(A);
    peaks(k) = f(i);
    fprintf('%s: rms %.3f g, biggest peak %.0f Hz (%.3f g)\n', ...
            varargin{k}, sqrt(mean(az .^ 2)), f(i), top);
    plot(f, A, 'LineWidth', 1.5)
    names{end + 1} = varargin{k};
  end
  xlabel('Frequency (Hz)'); ylabel('Shaking (g)')
  legend(names, 'Interpreter', 'none'); grid on
end

function d = readLog(name)
  fid = fopen(name);
  if fid < 0, error('Cannot open %s', name); end
  d = [];
  line = fgetl(fid);
  while ischar(line)
    v = sscanf(line, '%f,')';
    if numel(v) == 5, d(end + 1, :) = v; end      % skips the header lines
    line = fgetl(fid);
  end
  fclose(fid);
end
