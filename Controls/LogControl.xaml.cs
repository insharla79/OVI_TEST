using System;
using System.Collections.ObjectModel;
using System.Windows.Controls;

namespace OVI.Controls
{
    public class LogEntry
    {
        public string Time    { get; set; }
        public string Level   { get; set; }
        public string Message { get; set; }
    }

    public partial class LogControl : UserControl
    {
        private ObservableCollection<LogEntry> _logs = new ObservableCollection<LogEntry>();

        public LogControl()
        {
            InitializeComponent();
            dgLog.ItemsSource = _logs;
        }

        public void AddLog(string level, string message)
        {
            _logs.Add(new LogEntry
            {
                Time    = DateTime.Now.ToString("HH:mm:ss.fff"),
                Level   = level,
                Message = message
            });
            dgLog.ScrollIntoView(dgLog.Items[dgLog.Items.Count - 1]);
        }

        private void TxtSearch_TextChanged(object sender, TextChangedEventArgs e) => ApplyFilter();
        private void CbLevel_SelectionChanged(object sender, SelectionChangedEventArgs e) => ApplyFilter();

        private void ApplyFilter()
        {
            var keyword = txtSearch.Text.ToLower();
            var level   = (cbLevel.SelectedItem as ComboBoxItem)?.Content?.ToString() ?? "ALL";
            var view    = System.Windows.Data.CollectionViewSource.GetDefaultView(_logs);
            view.Filter = o =>
            {
                var entry = (LogEntry)o;
                bool levelOk = level == "ALL" || entry.Level == level;
                bool keyOk   = string.IsNullOrEmpty(keyword) ||
                               entry.Message.ToLower().Contains(keyword);
                return levelOk && keyOk;
            };
        }

        private void BtnClear_Click(object sender, System.Windows.RoutedEventArgs e)
            => _logs.Clear();
    }
}
