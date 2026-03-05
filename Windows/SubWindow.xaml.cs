using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;
using OVI.Views;

namespace OVI.Windows
{
    public partial class SubWindow : Window
    {
        private readonly Page[] _pages;
        private int _currentIndex = -1;

        private static readonly SolidColorBrush ActiveBg     = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#505050"));
        private static readonly SolidColorBrush ActiveFg     = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#00b4d8"));
        private static readonly SolidColorBrush ActiveBorder = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#00b4d8"));
        private static readonly SolidColorBrush InactiveBg   = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#3c3c3c"));
        private static readonly SolidColorBrush InactiveFg   = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#a0a0a0"));

        public SubWindow()
        {
            InitializeComponent();
            _pages = new Page[]
            {
                new CameraView(),
                new SimulatorView(),
                new CommView(),
                new InterlockView(),
                new SystemLogView(),
                new SettingsView()
            };
            NavigateTo(0);
        }

        public void NavigateTo(int index)
        {
            if (index < 0 || index >= _pages.Length) return;
            _currentIndex = index;
            mainFrame.Navigate(_pages[index]);
            UpdateMenuStyle();
        }

        private void UpdateMenuStyle()
        {
            var buttons = new[] { btnCamera, btnSimulator, btnComm,
                                   btnInterlock, btnSystemLog, btnSettings };
            for (int i = 0; i < buttons.Length; i++)
            {
                bool active = (i == _currentIndex);
                buttons[i].Background   = active ? ActiveBg   : InactiveBg;
                buttons[i].Foreground   = active ? ActiveFg   : InactiveFg;
                buttons[i].BorderBrush  = active ? ActiveBorder : Brushes.Transparent;
                if (active) buttons[i].FontWeight = FontWeights.Bold;
                else        buttons[i].FontWeight = FontWeights.Normal;
            }
        }

        private void MenuBtn_Click(object sender, RoutedEventArgs e)
        {
            if (sender is Button btn && btn.Tag is string tag)
                NavigateTo(int.Parse(tag));
        }

        private void TitleBar_MouseLeftButtonDown(object sender, System.Windows.Input.MouseButtonEventArgs e)
            => DragMove();

        private void BtnClose_Click(object sender, RoutedEventArgs e)
            => Hide();
    }
}
