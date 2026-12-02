import { Injectable, inject } from '@angular/core';
import { environment } from '../../../../environments/environment';
import { HttpClient } from '@angular/common/http';

@Injectable({
  providedIn: 'root'
})
export class ProfileService {
  private http = inject(HttpClient);

  private controlApi = `${environment.control_url}`;
  private juristicApi = `${environment.juristic_url}`;

  getBasicInfo() {
    return this.http.get(`${this.controlApi}`)
  }
}
