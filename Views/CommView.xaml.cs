using System;
using System.Collections.ObjectModel;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using OVI.Dialogs;

namespace OVI.Views
{
    public class PacketEntry
    {
        public string Time      { get; set; }
        public string Direction { get; set; }
        public string Type      { get; set; }
        public string Size      { get; set; }
        public string Status    { get; set; }
    }

    public partial class CommView : Page
    {
        private ObservableCollection<PacketEntry> _packets = new ObservableCollection<PacketEntry>();

        public CommView()
        {
            InitializeComponent();
            dgPacket.ItemsSource = _packets;
        }

        private void TxtHostAddr_Click(object sender, MouseButtonEventArgs e)
        {
            var dlg = new HostConnDialog();
            dlg.ConnectionAccepted += (ip, port) =>
            {
                txtHostAddr.Text = $"{ip} : {port}";
            };
            dlg.ShowDialog();
        }

        private void BtnSend_Click(object sender, RoutedEventArgs e)
        {
            _packets.Add(new PacketEntry
            {
                Time      = DateTime.Now.ToString("HH:mm:ss.fff"),
                Direction = "TX",
                Type      = txtCmd.Text,
                Size      = txtCmd.Text.Length.ToString(),
                Status    = "OK"
            });
        }

        private void BtnClearLog_Click(object sender, RoutedEventArgs e) => _packets.Clear();
    }
}
