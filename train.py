import json, pandas as pd
from sklearn.ensemble import RandomForestClassifier as RF
from sklearn.model_selection import train_test_split
from sklearn.metrics import precision_score, recall_score, f1_score, average_precision_score, confusion_matrix
d = pd.read_csv("data/ai4i2020.csv", encoding="utf-8-sig")
X = d[["Air temperature [K]","Process temperature [K]","Rotational speed [rpm]","Torque [Nm]","Tool wear [min]"]].copy()
X["power"] = X["Torque [Nm]"] * X["Rotational speed [rpm]"] * 0.10472
X["temp_diff"] = X["Process temperature [K]"] - X["Air temperature [K]"]
y = d["Machine failure"]  # failure-type columns are left out: they leak the answer
a, b, c, e = train_test_split(X.values, y, test_size=0.2, stratify=y, random_state=42)
m = RF(n_estimators=40, max_depth=8, min_samples_leaf=3, random_state=42).fit(a, c)
p = m.predict_proba(b)[:, 1]; h = p >= 0.3
metrics = dict(precision=precision_score(e,h), recall=recall_score(e,h), f1=f1_score(e,h),
               pr_auc=average_precision_score(e,p), confusion=confusion_matrix(e,h).tolist(), threshold=0.3)
trees = [[[int(t.feature[i]), round(float(t.threshold[i]),4), int(t.children_left[i]), int(t.children_right[i]),
           round(float(t.value[i][0][1]/t.value[i][0].sum()),4)] for i in range(t.node_count)]
         for t in (s.tree_ for s in m.estimators_)]
json.dump(dict(metrics=metrics, trees=trees), open("model.json","w"), separators=(",",":"))
print(metrics)
