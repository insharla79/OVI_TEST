using System.Windows.Controls;

namespace OVI.Controls
{
    public partial class StatusBarControl : UserControl
    {
        public StatusBarControl() => InitializeComponent();

        public void SetFps(double fps)          => txtFps.Text = fps.ToString("F1");
        public void SetDefects(int count)       => txtDefects.Text = count.ToString();
        public void SetDriveUsage(double pct)   { pbDrive.Value = pct; txtDrive.Text = $"{pct:F0}%"; }
        public void SetAutoDelete(bool enabled) => txtAutoDelete.Text = enabled ? "ON" : "OFF";
    }
}
