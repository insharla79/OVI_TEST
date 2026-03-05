using System.Collections.ObjectModel;
using System.Windows;
using System.Windows.Controls;

namespace OVI.Views
{
    public class InterlockEntry
    {
        public string Name   { get; set; }
        public bool   IsUsed { get; set; }
        public string Value  { get; set; }
    }

    public partial class InterlockView : Page
    {
        private ObservableCollection<InterlockEntry> _items = new ObservableCollection<InterlockEntry>
        {
            new InterlockEntry { Name = "Heartbeat",       IsUsed = true,  Value = "3000 ms" },
            new InterlockEntry { Name = "TimeOut",         IsUsed = true,  Value = "5000 ms" },
            new InterlockEntry { Name = "LightInterlock",  IsUsed = false, Value = "" },
            new InterlockEntry { Name = "ResultFail",      IsUsed = true,  Value = "5" },
            new InterlockEntry { Name = "CountInterlock",  IsUsed = false, Value = "" },
        };

        public InterlockView()
        {
            InitializeComponent();
            dgInterlock.ItemsSource = _items;
        }

        private void BtnSave_Click(object sender, RoutedEventArgs e)
            => MessageBox.Show("인터록 설정을 저장했습니다.", "저장", MessageBoxButton.OK);

        private void BtnLoad_Click(object sender, RoutedEventArgs e)
            => MessageBox.Show("인터록 설정을 불러왔습니다.", "불러오기", MessageBoxButton.OK);
    }
}
