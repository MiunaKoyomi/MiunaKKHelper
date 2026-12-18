using System;
using ChaCustom;
using KKAPI.Maker;
using UnityEngine;
using Object = UnityEngine.Object;

namespace MiunaKKHelper;

public sealed class MakerCameraColorCleanup : IDisposable
{
    Camera adjustedCamera;
    bool previousHdr;
    bool subscribed;

    public void Start()
    {
        if (subscribed) return;
        subscribed = true;
        MakerAPI.MakerFinishedLoading += AdjustOnEvent;
        MakerAPI.ReloadCustomInterface += AdjustOnEvent;
        MakerAPI.MakerExiting += RestoreOnExit;
        Adjust();
    }

    void AdjustOnEvent(object sender, EventArgs args) => Adjust();

    void Adjust()
    {
        if (!MakerAPI.InsideMaker) return;
        var render = Object.FindObjectOfType<CustomRender>();
        var camera = render ? render.GetComponent<Camera>() : null;
        if (!camera || camera.targetTexture || camera.clearFlags != CameraClearFlags.Depth) return;
        if (camera == adjustedCamera)
        {
            if (camera.allowHDR) camera.allowHDR = false;
            return;
        }
        Restore();
        if (!camera.allowHDR) return;

        // This Unity 5.6 Maker camera renders over a separate background camera.
        // The HDR intermediate retains previous color when only depth is cleared.
        adjustedCamera = camera;
        previousHdr = camera.allowHDR;
        camera.allowHDR = false;
    }

    void RestoreOnExit(object sender, EventArgs args) => Restore();

    void Restore()
    {
        if (adjustedCamera) adjustedCamera.allowHDR = previousHdr;
        adjustedCamera = null;
    }

    public void Dispose()
    {
        if (subscribed)
        {
            MakerAPI.MakerFinishedLoading -= AdjustOnEvent;
            MakerAPI.ReloadCustomInterface -= AdjustOnEvent;
            MakerAPI.MakerExiting -= RestoreOnExit;
            subscribed = false;
        }
        Restore();
    }
}
