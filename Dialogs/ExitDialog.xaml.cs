using System.Windows;

namespace OVI.Dialogs
{
    public partial class ExitDialog : Window
    {
        public ExitDialog() => InitializeComponent();

        private void BtnExit_Click(object sender, RoutedEventArgs e)
            => Application.Current.Shutdown();

        private void BtnCancel_Click(object sender, RoutedEventArgs e)
            => Close();
    }
}
