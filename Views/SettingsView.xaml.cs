using System.Windows;
using System.Windows.Controls;

namespace OVI.Views
{
    public partial class SettingsView : Page
    {
        public SettingsView() => InitializeComponent();

        private void BtnSave_Click(object sender, RoutedEventArgs e)
            => MessageBox.Show("설정을 저장했습니다.", "저장", MessageBoxButton.OK);

        private void BtnLoad_Click(object sender, RoutedEventArgs e)
            => MessageBox.Show("설정을 불러왔습니다.", "불러오기", MessageBoxButton.OK);
    }
}
