# BoneVoyage · Viewing a shoulder fracture in 3D

*Biomedical Engineering team project, King’s College London*

A single bone fragment can appear on several CT slices. When several fragments overlap in the same view, it can be hard to tell how far each one has shifted or turned. Our team built BoneVoyage to help orthopaedic surgeons examine a proximal humerus fracture in 3D before surgery.

[View the project poster (PDF)](./BoneVoyage-Poster.pdf)

## From CT slices to an interactive model

We segmented the fragments in 3D Slicer and smoothed their surfaces in Blender, taking care to preserve the shape of the fracture faces. I implemented the zoom, rotation and translation controls in Unity. In the viewer, users can move one fragment away from the others and turn it to see a surface that was hidden from view.

We connected the viewer to a Looking Glass display so users could see the relative depth of the fragments without a headset.

## Where the model needed correction

At the thinnest edges of some fragments, CT values fell below the segmentation threshold. We restored the missing outlines by hand. We built the prototype from a single patient’s scan. To assess how reliably the same threshold captures fragment boundaries, we would need to test it across a wider range of fracture patterns.

---

<details>
<summary><strong>한국어로 읽기</strong></summary>

## BoneVoyage · 근위 상완골 골절의 3D 시각화

*King’s College London 의공학 팀 프로젝트*

CT에서는 골편 하나가 여러 단면에 걸쳐 보입니다. 한 화면에 여러 골편이 겹쳐 보이면 각각 얼마나 이동하고 회전했는지 파악하기 어렵습니다. 저희 팀은 정형외과 의사가 수술 전에 근위 상완골 골절 부위를 입체적으로 살펴볼 수 있도록 BoneVoyage를 만들었습니다.

[프로젝트 포스터 보기 (PDF)](./BoneVoyage-Poster.pdf)

### CT 영상에서 골편을 분리하고 움직이기까지

팀에서 3D Slicer로 골편을 하나씩 분리한 뒤, 골절면의 형태를 최대한 유지하며 Blender로 표면을 다듬었습니다. 저는 Unity에서 확대·축소, 회전, 이동 기능을 구현했습니다. 골편 하나를 따로 떼어 돌려 보면 옆 골편에 가려져 있던 골절면까지 확인할 수 있습니다.

헤드셋을 쓰지 않고도 골편 사이의 깊이 차이를 볼 수 있도록 Looking Glass 디스플레이에 연결했습니다.

### 직접 보정한 부분과 검증 범위

일부 골편의 얇은 가장자리에서 CT값이 분할 기준보다 낮아 윤곽이 끊겼습니다. 이 부분은 팀에서 수작업으로 보정했습니다. 시제품에는 환자 한 명의 CT 영상을 사용했습니다. 같은 기준으로 골편의 경계를 얼마나 정확히 재현할 수 있는지 판단하려면 골절 양상이 다른 사례에도 적용해 볼 필요가 있습니다.

</details>
