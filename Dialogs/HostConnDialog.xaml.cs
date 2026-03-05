using System;
using System.Net.Sockets;
using System.Windows;

namespace OVI.Dialogs
{
    public partial class HostConnDialog : Window
    {
        public event Action<string, int> ConnectionAccepted;

        public HostConnDialog() => InitializeComponent();

        private void BtnTest_Click(object sender, RoutedEventArgs e)
        {
            txtTestResult.Text = "테스트 중...";
            txtTestResult.Foreground = System.Windows.Media.Brushes.Gray;

            if (!int.TryParse(txtPort.Text, out int port))
            {
                txtTestResult.Text = "✕ 포트 오류";
                txtTestResult.Foreground = System.Windows.Media.Brushes.OrangeRed;
                return;
            }

            try
            {
                using (var tcp = new TcpClient())
                {
                    var result = tcp.BeginConnect(txtIP.Text, port, null, null);
                    bool success = result.AsyncWaitHandle.WaitOne(TimeSpan.FromSeconds(3));
                    if (success && tcp.Connected)
                    {
                        txtTestResult.Text = "✔ 연결 성공";
                        txtTestResult.Foreground = System.Windows.Media.Brushes.LightGreen;
                        btnConnect.IsEnabled = true;
                    }
                    else
                    {
                        txtTestResult.Text = "✕ 연결 실패";
                        txtTestResult.Foreground = System.Windows.Media.Brushes.OrangeRed;
                        btnConnect.IsEnabled = false;
                    }
                }
            }
            catch
            {
                txtTestResult.Text = "✕ 연결 실패";
                txtTestResult.Foreground = System.Windows.Media.Brushes.OrangeRed;
                btnConnect.IsEnabled = false;
            }
        }

        private void BtnConnect_Click(object sender, RoutedEventArgs e)
        {
            if (int.TryParse(txtPort.Text, out int port))
                ConnectionAccepted?.Invoke(txtIP.Text, port);
            Close();
        }

        private void BtnCancel_Click(object sender, RoutedEventArgs e) => Close();
    }
}
