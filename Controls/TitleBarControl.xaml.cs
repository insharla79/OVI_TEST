using System;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Threading;

namespace OVI.Controls
{
    public partial class TitleBarControl : UserControl
    {
        public static readonly RoutedEvent OnExitRequestedEvent =
            EventManager.RegisterRoutedEvent(nameof(OnExitRequested),
                RoutingStrategy.Bubble, typeof(RoutedEventHandler), typeof(TitleBarControl));

        public static readonly RoutedEvent OnSettingsRequestedEvent =
            EventManager.RegisterRoutedEvent(nameof(OnSettingsRequested),
                RoutingStrategy.Bubble, typeof(RoutedEventHandler), typeof(TitleBarControl));

        public event RoutedEventHandler OnExitRequested
        {
            add    { AddHandler(OnExitRequestedEvent, value); }
            remove { RemoveHandler(OnExitRequestedEvent, value); }
        }

        public event RoutedEventHandler OnSettingsRequested
        {
            add    { AddHandler(OnSettingsRequestedEvent, value); }
            remove { RemoveHandler(OnSettingsRequestedEvent, value); }
        }

        private DispatcherTimer _timer;

        public TitleBarControl()
        {
            InitializeComponent();
            StartClock();
        }

        private void StartClock()
        {
            _timer = new DispatcherTimer { Interval = TimeSpan.FromSeconds(1) };
            _timer.Tick += (s, e) =>
                txtDateTime.Text = DateTime.Now.ToString("yyyy-MM-dd HH:mm:ss");
            _timer.Start();
        }

        private void BtnExit_Click(object sender, RoutedEventArgs e)
            => RaiseEvent(new RoutedEventArgs(OnExitRequestedEvent));

        private void BtnSettings_Click(object sender, RoutedEventArgs e)
            => RaiseEvent(new RoutedEventArgs(OnSettingsRequestedEvent));
    }
}
