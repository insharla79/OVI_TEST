using System.Windows;
using OVI.Dialogs;
using OVI.Windows;

namespace OVI
{
    public partial class MainWindow : Window
    {
        private SubWindow _subWindow;

        public MainWindow()
        {
            InitializeComponent();
            _subWindow = new SubWindow();
            _subWindow.Show();
        }

        private void TitleBar_OnExitRequested(object sender, RoutedEventArgs e)
        {
            var dlg = new ExitDialog { Owner = this };
            dlg.ShowDialog();
        }

        private void TitleBar_OnSettingsRequested(object sender, RoutedEventArgs e)
        {
            _subWindow.NavigateTo(5); // Settings 탭
            _subWindow.Show();
            _subWindow.Activate();
        }
    }
}
