using System.Windows;
using System.Windows.Controls;

namespace OVI.Views
{
    public partial class CameraView : Page
    {
        public CameraView() => InitializeComponent();
        private void BtnLive_Click(object sender, RoutedEventArgs e)  => txtStatus.Text = "● LIVE";
        private void BtnStop_Click(object sender, RoutedEventArgs e)  => txtStatus.Text = "● STOPPED";
        private void BtnGrab_Click(object sender, RoutedEventArgs e)  => txtStatus.Text = "● GRABBED";
        private void BtnSave_Click(object sender, RoutedEventArgs e)  => txtStatus.Text = "● SAVED";
    }
}
